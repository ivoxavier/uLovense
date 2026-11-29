/*
 * 2022-2026  Ivo Xavier
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; version 3.
 *
 * uLovense is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */



#include "BluetoothManager.h"

#include <QDebug>
#include <QBluetoothAddress>
#include <QBluetoothUuid>
#include <QLowEnergyDescriptor>
#include <QTimer>
#include <QtGlobal>

BluetoothManager::BluetoothManager(QObject *parent)
    : QObject(parent),
      discoveryAgent(new QBluetoothDeviceDiscoveryAgent(this)),
      m_scanning(false)
{
    qInfo() << "[uLovense][Bluetooth] BluetoothManager initialized";

    discoveryAgent->setLowEnergyDiscoveryTimeout(10000);

    connect(discoveryAgent,
            &QBluetoothDeviceDiscoveryAgent::deviceDiscovered,
            this,
            &BluetoothManager::onDeviceDiscovered);

    connect(discoveryAgent,
            &QBluetoothDeviceDiscoveryAgent::deviceUpdated,
            this,
            &BluetoothManager::onDeviceUpdated);

    connect(discoveryAgent,
            &QBluetoothDeviceDiscoveryAgent::finished,
            this,
            &BluetoothManager::onScanFinished);

    connect(discoveryAgent,
            &QBluetoothDeviceDiscoveryAgent::canceled,
            this,
            &BluetoothManager::onScanCanceled);

    connect(discoveryAgent,
            QOverload<QBluetoothDeviceDiscoveryAgent::Error>::of(
                &QBluetoothDeviceDiscoveryAgent::error),
            this,
            &BluetoothManager::onScanError);
}

BluetoothManager::~BluetoothManager()
{
    if (discoveryAgent && discoveryAgent->isActive()) {
        discoveryAgent->disconnect(this);
        discoveryAgent->stop();
    }
    if (m_connected) {
        sendCommand(QStringLiteral("Vibrate:0;"));
    }
    cleanupController();
}

bool BluetoothManager::scanning() const { return m_scanning; }
bool BluetoothManager::connecting() const { return m_connecting; }
bool BluetoothManager::connected() const { return m_connected; }
QString BluetoothManager::connectedDeviceName() const { return m_connectedDeviceName; }
QString BluetoothManager::connectedDeviceAddress() const { return m_connectedDeviceAddress; }
int BluetoothManager::batteryLevel() const { return m_batteryLevel; }

bool BluetoothManager::isLovenseDevice(const QBluetoothDeviceInfo &info)
{
    const bool lowEnergy = info.coreConfigurations().testFlag(
        QBluetoothDeviceInfo::LowEnergyCoreConfiguration);
    if (!lowEnergy) {
        return false;
    }

    const QString name = info.name().trimmed();
    if (name.startsWith(QStringLiteral("LVS-"), Qt::CaseInsensitive) ||
        name.contains(QStringLiteral("Lovense"), Qt::CaseInsensitive)) {
        return true;
    }

    const QList<QBluetoothUuid> serviceUuids = info.serviceUuids();
    for (const QBluetoothUuid &uuid : serviceUuids) {
        if (uuid.toString().toLower().contains(QStringLiteral("4bd4-bbd5-a6920e4c5653"))) {
            return true;
        }
    }

    return false;
}

bool BluetoothManager::isLovenseControlService(const QBluetoothUuid &uuid)
{
    const QString lower = uuid.toString().toLower();
    // Lovense custom UART services (e.g., 53300001-0023-4bd4-bbd5-a6920e4c5653,
    // 50300001-0023/0024-4bd4-bbd5-a6920e4c5653, 5a300001-..., etc.)
    if (lower.contains(QStringLiteral("4bd4-bbd5-a6920e4c5653"))) {
        return true;
    }
    // Nordic UART Service (2nd-gen Lovense devices)
    if (lower.contains(QStringLiteral("6e400001-b5a3-f393-e0a9-e50e24dcca9e"))) {
        return true;
    }
    // Legacy 1st-gen Lovense UART services
    if (lower.contains(QStringLiteral("0000fff0-0000-1000-8000-00805f9b34fb")) ||
        lower.contains(QStringLiteral("00001910-0000-1000-8000-00805f9b34fb"))) {
        return true;
    }
    return false;
}

void BluetoothManager::setConnecting(bool value)
{
    if (m_connecting != value) {
        m_connecting = value;
        emit connectingChanged();
    }
}

void BluetoothManager::startScan()
{
    if (discoveryAgent->isActive()) {
        qWarning() << "[uLovense][Bluetooth] Search in course";
        return;
    }

    m_discoveredDevices.clear();
    qInfo() << "[uLovense][Bluetooth] Search for Lovense start...";

    m_scanning = true;
    emit scanningChanged();

    discoveryAgent->start(QBluetoothDeviceDiscoveryAgent::LowEnergyMethod);
}

void BluetoothManager::stopScan()
{
    if (!discoveryAgent->isActive()) {
        qWarning() << "[uLovense][Bluetooth] No serch ative";
        return;
    }

    qInfo() << "[uLovense][Bluetooth] Cancel BLE search...";
    discoveryAgent->stop();
}

void BluetoothManager::onDeviceDiscovered(const QBluetoothDeviceInfo &info)
{
    handleDiscoveredDevice(info);
}

void BluetoothManager::onDeviceUpdated(const QBluetoothDeviceInfo &info,
                                       QBluetoothDeviceInfo::Fields)
{
    handleDiscoveredDevice(info);
}

void BluetoothManager::handleDiscoveredDevice(const QBluetoothDeviceInfo &info)
{
    if (!isLovenseDevice(info)) {
        return;
    }

    const QString name = info.name().trimmed();
    const QString address = info.address().toString();
    const bool lowEnergy = info.coreConfigurations().testFlag(
        QBluetoothDeviceInfo::LowEnergyCoreConfiguration);

    bool alreadyKnown = false;
    bool nameChanged = false;
    for (int i = 0; i < m_discoveredDevices.size(); ++i) {
        if (m_discoveredDevices[i].address() == info.address()) {
            nameChanged = (m_discoveredDevices[i].name() != info.name());
            m_discoveredDevices[i] = info;
            alreadyKnown = true;
            break;
        }
    }

    if (!alreadyKnown) {
        m_discoveredDevices.append(info);
        qInfo() << "[uLovense][Bluetooth] Lovense Device found:"
                << name << address << "BLE:" << lowEnergy;
        emit deviceFound(name, address, lowEnergy);
    } else if (nameChanged) {
        qInfo() << "[uLovense][Bluetooth] Lovense Device updated:"
                << name << address;
        emit deviceFound(name, address, lowEnergy);
    }
}

void BluetoothManager::onScanFinished()
{
    if (m_scanning) {
        m_scanning = false;
        emit scanningChanged();
    }
    qInfo() << "[uLovense][Bluetooth] BLE search complete. Lovenese deevices:"
            << m_discoveredDevices.size();
    emit scanFinished();
}

void BluetoothManager::onScanCanceled()
{
    if (m_scanning) {
        m_scanning = false;
        emit scanningChanged();
    }
    qInfo() << "[uLovense][Bluetooth] BLE search canceled";
    emit scanFinished();
}

void BluetoothManager::onScanError(QBluetoothDeviceDiscoveryAgent::Error error)
{
    if (m_scanning) {
        m_scanning = false;
        emit scanningChanged();
    }

    const QString message = discoveryAgent->errorString();
    qWarning() << "[uLovense][Bluetooth] ERROR:" << error << "Details:" << message;
    emit scanError(message);
}

void BluetoothManager::cleanupController()
{
    if (m_uartService) {
        m_uartService->disconnect(this);
        m_uartService->deleteLater();
        m_uartService = nullptr;
    }
    m_txChar = QLowEnergyCharacteristic();
    m_rxChar = QLowEnergyCharacteristic();
    m_initialBatteryQueried = false;

    if (m_controller) {
        m_controller->disconnect(this);
        if (m_controller->state() != QLowEnergyController::UnconnectedState) {
            m_controller->disconnectFromDevice();
        }
        m_controller->deleteLater();
        m_controller = nullptr;
    }

    setConnecting(false);

    if (m_connected || !m_connectedDeviceName.isEmpty() || !m_connectedDeviceAddress.isEmpty()) {
        m_connected = false;
        m_connectedDeviceName.clear();
        m_connectedDeviceAddress.clear();
        emit connectedChanged();
    }

    if (m_batteryLevel != 0) {
        m_batteryLevel = 0;
        emit batteryLevelChanged();
    }
}

void BluetoothManager::connectToAddress(const QString &address)
{
    if (m_connecting) {
        qWarning() << "[uLovense][Bluetooth] Connecting, request ignored.";
        return;
    }

    if (m_connected && m_connectedDeviceAddress.compare(address, Qt::CaseInsensitive) == 0) {
        qInfo() << "[uLovense][Bluetooth] Device already connected:" << address;
        return;
    }

    if (discoveryAgent->isActive()) {
        discoveryAgent->stop();
    }

    QBluetoothDeviceInfo target;
    bool found = false;
    for (const QBluetoothDeviceInfo &dev : m_discoveredDevices) {
        if (dev.address().toString().compare(address, Qt::CaseInsensitive) == 0) {
            target = dev;
            found = true;
            break;
        }
    }

    if (!found) {
        const QString msg = tr("Lovense device not found in scan list: %1").arg(address);
        qWarning() << "[uLovense][Bluetooth]" << msg;
        emit deviceError(msg);
        return;
    }

    const bool hadActiveController = (m_controller != nullptr);
    cleanupController();
    setConnecting(true);

    if (hadActiveController) {
        // Give BlueZ a brief moment to release the previous LE connection before reconnecting
        QTimer::singleShot(350, this, [this, target]() {
            if (m_connecting) {
                startControllerConnection(target);
            }
        });
    } else {
        startControllerConnection(target);
    }
}

void BluetoothManager::startControllerConnection(const QBluetoothDeviceInfo &target)
{
    const QString devAddress = target.address().toString();
    const QString devName = target.name().trimmed().isEmpty() ? devAddress : target.name().trimmed();

    qInfo() << "[uLovense][Bluetooth] Connecting to" << devName << devAddress;
    m_connectedDeviceName = devName;
    m_connectedDeviceAddress = devAddress;

    m_controller = QLowEnergyController::createCentral(target, this);
    if (!m_controller) {
        const QString msg = tr("Failed to create BLE controller for %1").arg(devName);
        qWarning() << "[uLovense][Bluetooth]" << msg;
        cleanupController();
        emit deviceError(msg);
        return;
    }

    connect(m_controller, &QLowEnergyController::connected,
            this, &BluetoothManager::onControllerConnected);
    connect(m_controller, &QLowEnergyController::disconnected,
            this, &BluetoothManager::onControllerDisconnected);
    connect(m_controller, &QLowEnergyController::serviceDiscovered,
            this, &BluetoothManager::onServiceDiscovered);
    connect(m_controller, &QLowEnergyController::discoveryFinished,
            this, &BluetoothManager::onServiceDiscoveryFinished);
    connect(m_controller,
            QOverload<QLowEnergyController::Error>::of(&QLowEnergyController::error),
            this, &BluetoothManager::onControllerError);

    m_controller->connectToDevice();
}

void BluetoothManager::disconnectDevice()
{
    if (m_connected) {
        sendCommand(QStringLiteral("Vibrate:0;"));
    }
    qInfo() << "[uLovense][Bluetooth] Shutdowning device...";
    cleanupController();
}

void BluetoothManager::onControllerConnected()
{
    if (!m_controller) {
        return;
    }
    qInfo() << "[uLovense][Bluetooth] Connected to GATT! Finding Services..";
    m_controller->discoverServices();
}

void BluetoothManager::onControllerDisconnected()
{
    qInfo() << "[uLovense][Bluetooth] Device disconected.";
    cleanupController();
}

void BluetoothManager::onControllerError(QLowEnergyController::Error error)
{
    const QString msg = m_controller ? m_controller->errorString() : tr("BLE connection error");
    qWarning() << "[uLovense][Bluetooth] Error GATT:" << error << msg;
    cleanupController();
    emit deviceError(msg);
}

void BluetoothManager::onServiceDiscovered(const QBluetoothUuid &newService)
{
    qDebug() << "[uLovense][Bluetooth] GATT service:" << newService.toString();
}

void BluetoothManager::onServiceDiscoveryFinished()
{
    if (!m_controller) {
        return;
    }

    const QList<QBluetoothUuid> services = m_controller->services();
    for (const QBluetoothUuid &uuid : services) {
        if (isLovenseControlService(uuid)) {
            qInfo() << "[uLovense][Bluetooth] Lovense serivce selected:" << uuid.toString();

            m_uartService = m_controller->createServiceObject(uuid, this);
            if (!m_uartService) {
                continue;
            }

            connect(m_uartService, &QLowEnergyService::stateChanged,
                    this, &BluetoothManager::onServiceStateChanged);
            connect(m_uartService,
                    QOverload<QLowEnergyService::ServiceError>::of(&QLowEnergyService::error),
                    this, &BluetoothManager::onServiceError);
            connect(m_uartService, &QLowEnergyService::descriptorWritten,
                    this, &BluetoothManager::onDescriptorWritten);
            connect(m_uartService, &QLowEnergyService::characteristicChanged,
                    this, &BluetoothManager::onCharacteristicChanged);

            m_uartService->discoverDetails();
            return;
        }
    }

    const QString msg = tr("Lovense control service (UART/GATT) not found.");
    qWarning() << "[uLovense][Bluetooth]" << msg;
    cleanupController();
    emit deviceError(msg);
}

void BluetoothManager::onServiceError(QLowEnergyService::ServiceError error)
{
    qWarning() << "[uLovense][Bluetooth] Error on service GATT:" << error;
}

void BluetoothManager::onServiceStateChanged(QLowEnergyService::ServiceState newState)
{
    if (newState != QLowEnergyService::ServiceDiscovered || !m_uartService) {
        return;
    }

    bool cccdWritePending = false;

    for (const QLowEnergyCharacteristic &ch : m_uartService->characteristics()) {
        const QString chUuid = ch.uuid().toString().toLower();
        qInfo() << "[uLovense][Bluetooth] Characteristic:" << chUuid
                << "props:" << ch.properties();

        const bool isWritable =
            ch.properties().testFlag(QLowEnergyCharacteristic::Write) ||
            ch.properties().testFlag(QLowEnergyCharacteristic::WriteNoResponse);
        if (isWritable) {
            // Prefer Lovense TX characteristic (...0002-... or ...fff2-...) if multiple writable chars exist
            const bool looksLikeTx = chUuid.contains(QStringLiteral("0002-")) ||
                                     chUuid.contains(QStringLiteral("0000fff2-"));
            if (!m_txChar.isValid() || looksLikeTx) {
                m_txChar = ch;
            }
        }

        if (ch.properties().testFlag(QLowEnergyCharacteristic::Notify)) {
            const bool looksLikeRx = chUuid.contains(QStringLiteral("0003-")) ||
                                     chUuid.contains(QStringLiteral("0000fff1-"));
            if (!m_rxChar.isValid() || looksLikeRx) {
                m_rxChar = ch;
            }
        }
    }

    if (!m_txChar.isValid()) {
        const QString msg = tr("Write characteristic (TX) not found.");
        qWarning() << "[uLovense][Bluetooth]" << msg;
        cleanupController();
        emit deviceError(msg);
        return;
    }

    if (m_rxChar.isValid()) {
        QLowEnergyDescriptor cccd = m_rxChar.descriptor(
            QBluetoothUuid::DescriptorType::ClientCharacteristicConfiguration);
        if (cccd.isValid()) {
            qInfo() << "[uLovense][Bluetooth] Enabling RX notifications:" << m_rxChar.uuid().toString();
            m_uartService->writeDescriptor(cccd, QByteArray::fromHex("0100"));
            cccdWritePending = true;
        }
    }

    m_connected = true;
    setConnecting(false);
    emit connectedChanged();
    qInfo() << "[uLovense][Bluetooth] COnnected TX:" << m_txChar.uuid().toString()
            << "RX:" << (m_rxChar.isValid() ? m_rxChar.uuid().toString() : QStringLiteral("N/A"));

    if (cccdWritePending) {
        // Fallback in case descriptorWritten is not emitted by BlueZ backend
        QTimer::singleShot(500, this, [this]() {
            if (m_connected && !m_initialBatteryQueried) {
                m_initialBatteryQueried = true;
                queryBattery();
            }
        });
    } else {
        m_initialBatteryQueried = true;
        queryBattery();
    }
}

void BluetoothManager::onDescriptorWritten(const QLowEnergyDescriptor &descriptor,
                                           const QByteArray &value)
{
    qDebug() << "[uLovense][Bluetooth] Descriptor wrote:" << descriptor.uuid().toString()
             << value.toHex();

    if (m_connected && !m_initialBatteryQueried) {
        m_initialBatteryQueried = true;
        queryBattery();
    }
}

void BluetoothManager::onCharacteristicChanged(const QLowEnergyCharacteristic &,
                                               const QByteArray &value)
{
    qDebug() << "[uLovense][Bluetooth] Received from device:" << value;
    parseDeviceResponse(value);
}

void BluetoothManager::parseDeviceResponse(const QByteArray &raw)
{
    // Lovense Responses are separate by ';' (ex.: "85;", "OK;", "OK;85;")
    const QString text = QString::fromUtf8(raw).trimmed();
    const QStringList tokens = text.split(';');

    for (const QString &token : tokens) {
        const QString cleaned = token.trimmed();
        if (cleaned.isEmpty()) {
            continue;
        }
        bool ok = false;
        const int batt = cleaned.toInt(&ok);
        if (ok && batt >= 0 && batt <= 100) {
            if (m_batteryLevel != batt) {
                m_batteryLevel = batt;
                emit batteryLevelChanged();
            }
        }
    }
}

void BluetoothManager::sendCommand(const QString &command)
{
    if (!m_uartService || !m_txChar.isValid() || !m_connected) {
        qWarning() << "[uLovense][Bluetooth] Device not connected or TX invalid";
        return;
    }

    const QString formatted = command.endsWith(';') ? command : (command + ';');
    const QByteArray payload = formatted.toUtf8();

    const QLowEnergyService::WriteMode mode =
        m_txChar.properties().testFlag(QLowEnergyCharacteristic::WriteNoResponse)
            ? QLowEnergyService::WriteWithoutResponse
            : QLowEnergyService::WriteWithResponse;

    qDebug() << "[uLovense][Bluetooth] Sending command:" << formatted;
    m_uartService->writeCharacteristic(m_txChar, payload, mode);
}

void BluetoothManager::setVibration(int level)
{
    const int clamped = qBound(0, level, 20);
    sendCommand(QStringLiteral("Vibrate:%1;").arg(clamped));
}

void BluetoothManager::stopVibration()
{
    sendCommand(QStringLiteral("Vibrate:0;"));
}

void BluetoothManager::queryBattery()
{
    sendCommand(QStringLiteral("Battery;"));
}
