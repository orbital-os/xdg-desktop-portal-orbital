#pragma once

#include "base/dbus.h"

#include <cstdint>
#include <string>

class SettingsPortal
{
public:
    // `servicesConfig` is orbital-services' settings file, read once for
    // the dark mode until the live value arrives.
    SettingsPortal(orbital::base::dbus::Connection *bus, const std::string &servicesConfig);

    bool publish();

    uint32_t version() const { return 1; }

private:
    void readAll(orbital::base::dbus::MethodCall &call) const;
    void read(orbital::base::dbus::MethodCall &call) const;
    void setDarkMode(bool darkMode);
    void refreshAppearance();

    orbital::base::dbus::Connection *m_bus;
    orbital::base::dbus::Object m_object;
    orbital::base::dbus::Proxy m_appearance;
    orbital::base::dbus::Match m_darkModeChanged;
    orbital::base::dbus::NameWatch m_appearanceOwner;
    orbital::base::dbus::PendingCall m_refresh;
    uint32_t m_colorScheme = 2;
};
