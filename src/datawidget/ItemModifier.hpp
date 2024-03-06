/**
 * \file ItemModifier.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <string>
#include <configmaps/ConfigData.h>

// mars interfaces
#include <mars_interfaces/sim/JointInterface.h>

namespace mars
{
    namespace entity_view
    {
        struct ItemModifier
        {
            static std::vector<std::string> tokenizeConfigName(const std::string& name);
            static void modifyJointInterfaceItem(configmaps::ConfigMap& configMap, const std::string& name, const std::string& value, mars::interfaces::JointInterfaceItem& item);
        };
    } // end namespace entity_view
} // end namespace mars