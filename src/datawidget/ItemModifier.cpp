/**
 * \file ConfigItemHelper.cpp
 * \author Julian Liersch
 *
 */

/* Conventions:
 *   - the includes should be defined in the header file
 *   - atomic variables should use snake_case
 *   - instances of classes should use camelCase
 *   - method names are camelCase
 *   - always use braces
 *   - braces start in new line
 *   - indent with four tabs
 */
#include "ItemModifier.hpp"

#include <mars_utils/misc.h> // matchPattern

#include <iostream>
namespace mars
{
    namespace entity_view
    {
        std::vector<std::string> ItemModifier::tokenizeConfigName(const std::string& name)
        {
            std::vector<std::string> result;
            std::istringstream iss(name);
            std::string token;
            while(std::getline(iss, token, '/'))
            {
                result.push_back(token);
            }

            return result;
        }

        void ItemModifier::modifyJointInterfaceItem(configmaps::ConfigMap& configMap, const std::string& name, const std::string& value, mars::interfaces::JointInterfaceItem& item)
        {
            auto configNameTokens = tokenizeConfigName(name);
            const std::string& configItemName{configNameTokens.back()};
            const std::string& configGroupName{configNameTokens[configNameTokens.size()-2]};
            if (configGroupName == "anchor")
            {
                const mars::utils::Vector anchor 
                {
                    configMap[configGroupName]["x"],
                    configMap[configGroupName]["y"],
                    configMap[configGroupName]["z"]
                };
                item.jointInterface->setAnchor(anchor);
            }
            else if (configGroupName == "axis")
            {
                const mars::utils::Vector axis
                {
                    configMap[configGroupName]["x"],
                    configMap[configGroupName]["y"],
                    configMap[configGroupName]["z"]
                };
                item.jointInterface->setAxis(axis);
            }
            else if (configGroupName == "axis2")
            {
                const mars::utils::Vector axis
                {
                    configMap[configGroupName]["x"],
                    configMap[configGroupName]["y"],
                    configMap[configGroupName]["z"]
                };
                item.jointInterface->setAxis2(axis);
            }
            else if (configItemName == "velocity")
            {
                item.jointInterface->setVelocity(std::stod(value));
            }
            else if (configItemName == "velocity2")
            {
                item.jointInterface->setVelocity2(std::stod(value));
            }
            else if (configItemName == "torque")
            {
                item.jointInterface->setTorque(std::stod(value));
            }
            else if (configItemName == "torque2")
            {
                item.jointInterface->setTorque2(std::stod(value));
            }
            else if (configItemName == "low stop")
            {
                item.jointInterface->setLowStop(std::stod(value));
            }
            else if (configItemName == "high stop")
            {
                item.jointInterface->setHighStop(std::stod(value));
            }
            else if (configItemName == "low stop2")
            {
                item.jointInterface->setLowStop2(std::stod(value));
            }
            else if (configItemName == "high stop2")
            {
                item.jointInterface->setHighStop2(std::stod(value));
            }
            else if (configItemName == "cfm")
            {
                item.jointInterface->setCFM(std::stod(value));
            }
            else
            {
                throw std::logic_error(std::string{"Modification for "} + name + " not implemented");
            }
        }


    } // end namespace entity_view
} // end namespace mars