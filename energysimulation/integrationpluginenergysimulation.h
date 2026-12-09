// SPDX-License-Identifier: GPL-3.0-or-later

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*
* Copyright (C) 2013 - 2024, nymea GmbH
* Copyright (C) 2024 - 2026, chargebyte austria GmbH
*
* This file is part of nymea-plugins-simulation.
*
* nymea-plugins-simulation is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*
* nymea-plugins-simulation is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
* GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License
* along with nymea-plugins-simulation. If not, see <https://www.gnu.org/licenses/>.
*
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#ifndef INTEGRATIONPLUGINENERGYSIMULATION_H
#define INTEGRATIONPLUGINENERGYSIMULATION_H

#include "integrations/integrationplugin.h"
#include "extern-plugininfo.h"

class PluginTimer;

class IntegrationPluginEnergySimulation: public IntegrationPlugin
{
    Q_OBJECT

    Q_PLUGIN_METADATA(IID "io.nymea.IntegrationPlugin" FILE "integrationpluginenergysimulation.json")
    Q_INTERFACES(IntegrationPlugin)

public:
    explicit IntegrationPluginEnergySimulation(QObject *parent = nullptr);
    ~IntegrationPluginEnergySimulation() = default;

    void discoverThings(ThingDiscoveryInfo *info) override;
    void setupThing(ThingSetupInfo *info) override;
    void thingRemoved(Thing *thing) override;
    void executeAction(ThingActionInfo *info) override;

private slots:
    void updateSimulation();

private:
    QString generateRandomMacAddress() const;
    Thing *findFreeHlcVehicle() const;
    Thing *findFreeDcVehicle() const;
    Thing *findFreeAcVehicle() const;
    Thing *findFreeAcCharger() const;
    ThingDescriptor createHlcVehicleDescriptor() const;
    Thing *resolveConnectedVehicle(Thing *charger) const;
    Thing *resolveConnectedCharger(Thing *vehicle) const;
    void attachVehicleToCharger(Thing *charger, Thing *vehicle);
    void detachVehicleFromCharger(Thing *charger);
    void updateRfidEnrollmentAvailability(Thing *charger);
    double updateEvBatteryStateFromElapsedEnergy(Thing *vehicle, double requestedPower, double hours);
    void syncVehicleCapacityState(Thing *vehicle);
    void syncVehicleBatteryState(Thing *vehicle);
    QStringList phasesForConnection(const QString &phase) const;
    uint effectiveAcPhaseCount(Thing *charger, Thing *vehicle) const;
    QString acPhaseConnection(Thing *charger, uint phaseCount) const;
    void setWallboxPhaseMeasurements(Thing *charger, double power, const QString &phaseConnection, double consumedEnergy);
    void clearWallboxPhaseMeasurements(Thing *charger);
    void schedulePhaseSwitchIfCharging(Thing *charger, uint desiredPhaseCount);
    bool consumePendingPhaseSwitch(Thing *charger, Thing *vehicle, const QDateTime &now);
    void addPowerToPhaseTotals(QHash<QString, double> &phaseTotals, const QString &phase, double power) const;
    QPair<QDateTime, QDateTime> calculateSunriseSunset(qreal latitude, qreal longitude, const QDateTime &dateTime);

private:
    PluginTimer *m_timer = nullptr;
    PluginTimer *m_totalsTimer = nullptr;

};

#endif // INTEGRATIONPLUGINENERGYSIMULATION_H
