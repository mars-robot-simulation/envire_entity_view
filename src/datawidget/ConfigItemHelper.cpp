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

        configmaps::ConfigMap ConfigItemHelper::setupFromMarsJointInterfaceItem(const mars::interfaces::JointInterfaceItem& jointInterfaceItem)
        {
            configmaps::ConfigMap result;
            auto& ji = jointInterfaceItem.jointInterface;

            std::string name;
            ji->getName(&name);
            result["name"] = name;

            mars::utils::Vector anchor;
            ji->getAnchor(&anchor);
            result["anchor"] = ConfigItemHelper::setupFromMarsVector(anchor);

            mars::utils::Vector axis;
            ji->getAxis(&axis);
            result["axis"] = ConfigItemHelper::setupFromMarsVector(axis);
            mars::utils::Vector axis2;
            ji->getAxis2(&axis2);
            result["axis2"] = ConfigItemHelper::setupFromMarsVector(axis2);

            result["velocity"] = ji->getVelocity();
            result["velocity2"] = ji->getVelocity2();

            result["position"] = ji->getPosition();
            result["position2"] = ji->getPosition2();

            mars::utils::Vector force1;
            ji->getForce1(&force1);
            result["force1"] = ConfigItemHelper::setupFromMarsVector(force1);
            mars::utils::Vector force2;
            ji->getForce1(&force2);
            result["force2"] = ConfigItemHelper::setupFromMarsVector(force2);

            mars::utils::Vector torque1;
            ji->getTorque1(&torque1);
            result["torque1"] = ConfigItemHelper::setupFromMarsVector(torque1);
            mars::utils::Vector torque2;
            ji->getTorque1(&torque2);
            result["torque2"] = ConfigItemHelper::setupFromMarsVector(torque2);

            mars::utils::Vector axisTorque1;
            ji->getAxisTorque(&axisTorque1);
            result["axis torque"] = ConfigItemHelper::setupFromMarsVector(axisTorque1);
            mars::utils::Vector axisTorque2;
            ji->getAxis2Torque(&axisTorque2);
            result["axis2 torque"] = ConfigItemHelper::setupFromMarsVector(axisTorque2);

            mars::utils::Vector jointLoad;
            ji->getJointLoad(&jointLoad);
            result["joint load"] = ConfigItemHelper::setupFromMarsVector(jointLoad);

            result["motor torque"] = ji->getMotorTorque();
            result["low stop"] = ji->getLowStop();
            result["high stop"] = ji->getHighStop();
            result["low stop2"] = ji->getLowStop2();
            result["high stop2"] = ji->getHighStop2();
            result["cfm"] = ji->getCFM();            

            return result;
        }


    } // end namespace entity_view
} // end namespace mars