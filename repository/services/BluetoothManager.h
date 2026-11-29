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




#ifndef BLUETOOTHMANAGER_H
#define BLUETOOTHMANAGER_H

#include <QObject>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QBluetoothDeviceInfo>
#include <QLowEnergyController>
#include <QLowEnergyService>
#include <QLowEnergyCharacteristic>
#include <QLowEnergyDescriptor>
#include <QList>

class BluetoothManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool scanning READ scanning NOTIFY scanningChanged)
    Q_PROPERTY(bool connecting READ connecting NOTIFY connectingChanged)
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QString connectedDeviceName READ connectedDeviceName NOTIFY connectedChanged)
    Q_PROPERTY(QString connectedDeviceAddress READ connectedDeviceAddress NOTIFY connectedChanged)
    Q_PROPERTY(int batteryLevel READ batteryLevel NOTIFY batteryLevelChanged)

public:
    explicit BluetoothManager(QObject *parent = nullptr);
    ~BluetoothManager() override;

    bool scanning() const;
    bool connecting() const;
    bool connected() const;
    QString connectedDeviceName() const;
    QString connectedDeviceAddress() const;
    int batteryLevel() const;

    static bool isLovenseDevice(const QBluetoothDeviceInfo &info);
    static bool isLovenseControlService(const QBluetoothUuid &uuid);

    Q_INVOKABLE void startScan();
    Q_INVOKABLE void stopScan();
    Q_INVOKABLE void connectToAddress(const QString &address);
    Q_INVOKABLE void disconnectDevice();
    Q_INVOKABLE void sendCommand(const QString &command);
    Q_INVOKABLE void setVibration(int level);
    Q_INVOKABLE void stopVibration();
    Q_INVOKABLE void queryBattery();

signals:
    void scanningChanged();
    void connectingChanged();
    void connectedChanged();
    void batteryLevelChanged();
    void deviceFound(const QString &name, const QString &address, bool lowEnergy);
    void scanFinished();
    void scanError(const QString &message);
    void deviceError(const QString &message);

private slots:
    void onDeviceDiscovered(const QBluetoothDeviceInfo &info);
    void onDeviceUpdated(const QBluetoothDeviceInfo &info,
                         QBluetoothDeviceInfo::Fields updatedFields);
    void onScanFinished();
    void onScanCanceled();
    void onScanError(QBluetoothDeviceDiscoveryAgent::Error error);

    void onControllerConnected();
    void onControllerDisconnected();
    void onControllerError(QLowEnergyController::Error error);
    void onServiceDiscovered(const QBluetoothUuid &newService);
    void onServiceDiscoveryFinished();
    void onServiceStateChanged(QLowEnergyService::ServiceState newState);
    void onServiceError(QLowEnergyService::ServiceError error);
    void onDescriptorWritten(const QLowEnergyDescriptor &descriptor,
                             const QByteArray &value);
    void onCharacteristicChanged(const QLowEnergyCharacteristic &characteristic,
                                 const QByteArray &value);

private:
    void handleDiscoveredDevice(const QBluetoothDeviceInfo &info);
    void startControllerConnection(const QBluetoothDeviceInfo &target);
    void cleanupController();
    void setConnecting(bool value);
    void parseDeviceResponse(const QByteArray &raw);

    QBluetoothDeviceDiscoveryAgent *discoveryAgent;
    QList<QBluetoothDeviceInfo> m_discoveredDevices;

    QLowEnergyController *m_controller = nullptr;
    QLowEnergyService *m_uartService = nullptr;
    QLowEnergyCharacteristic m_txChar;
    QLowEnergyCharacteristic m_rxChar;

    bool m_scanning = false;
    bool m_connecting = false;
    bool m_connected = false;
    bool m_initialBatteryQueried = false;
    QString m_connectedDeviceName;
    QString m_connectedDeviceAddress;
    int m_batteryLevel = 0;
};

#endif // BLUETOOTHMANAGER_H
