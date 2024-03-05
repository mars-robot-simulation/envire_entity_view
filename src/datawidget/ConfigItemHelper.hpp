/**
 * \file ConfigItemHelper.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <mars_utils/mathUtils.h>
#include <configmaps/ConfigData.h>
#include <base/Pose.hpp>

// mars interfaces
#include <mars_interfaces/sim/JointInterface.h>

namespace mars
{
    namespace entity_view
    {
        struct ConfigItemHelper
        {
            // 3d Vectors
            static configmaps::ConfigItem setupFromMarsVector(const mars::utils::Vector& value);
            static configmaps::ConfigItem setupFromBaseVector3d(const base::Vector3d& value);

            // Rotations
            static configmaps::ConfigItem setupFromMarsQuaternion(const mars::utils::Quaternion& value, bool addEulerRotation = false);
            static configmaps::ConfigItem setupFromBaseQuaterniond(const base::Quaterniond& value, bool addEulerRotation = false);

            // Mars interfaces
            static configmaps::ConfigMap setupFromMarsJointInterfaceItem(const mars::interfaces::JointInterfaceItem& jointInterfaceItem);
        };
    } // end namespace entity_view
} // end namespace mars