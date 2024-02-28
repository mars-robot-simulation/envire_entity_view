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
#include "ConfigItemHelper.hpp"


namespace mars
{
    namespace entity_view
    {
        configmaps::ConfigItem ConfigItemHelper::setupFromMarsVector(const mars::utils::Vector& value)
        {
            configmaps::ConfigItem result;
            mars::utils::vectorToConfigItem(&result, const_cast<mars::utils::Vector*>(&value));
            return result;
        }

        configmaps::ConfigItem ConfigItemHelper::setupFromBaseVector3d(const base::Vector3d& value)
        {
            return setupFromMarsVector(static_cast<mars::utils::Vector>(value));
        }

        configmaps::ConfigItem ConfigItemHelper::setupFromMarsQuaternion(const mars::utils::Quaternion& value, bool addEulerRotation)
        {
            configmaps::ConfigItem quaternionConfigItem;
            mars::utils::quaternionToConfigItem(&quaternionConfigItem, const_cast<mars::utils::Quaternion*>(&value));
            
            if (!addEulerRotation)
            {
                return quaternionConfigItem;
            }

            configmaps::ConfigItem result;
            result["quaternion"] = quaternionConfigItem;

            //  rotation euler
            configmaps::ConfigItem eulerConfigItem;
            const mars::utils::sRotation eulerRotation = mars::utils::quaternionTosRotation(value);
            eulerConfigItem["alpha"] = eulerRotation.alpha;
            eulerConfigItem["beta"] = eulerRotation.beta;
            eulerConfigItem["gamma"] = eulerRotation.gamma; 
            result["euler"] = eulerConfigItem;

            return result;
        }

        configmaps::ConfigItem ConfigItemHelper::setupFromBaseQuaterniond(const base::Quaterniond& value, bool addEulerRotation)
        {
            return setupFromMarsQuaternion(static_cast<mars::utils::Quaternion>(value), addEulerRotation);
        }

    } // end namespace entity_view
} // end namespace mars