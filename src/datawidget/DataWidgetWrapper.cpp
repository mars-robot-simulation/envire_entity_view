/**
 * \file DataWidgetWrapper.cpp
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
#include "DataWidgetWrapper.hpp"

#include <iostream>

namespace mars
{
    namespace entity_view
    {
        DataWidgetWrapper::DataWidgetWrapper(QWidget* parent) :
            QWidget(parent),
            envireGraph_(std::const_pointer_cast<const envire::core::EnvireGraph>(mars::interfaces::ControlCenter::envireGraph)),
            dataWidget_(new mars::config_map_gui::DataWidget{this, nullptr, true})
        {
            dataWidget_->setDisabled(true);
            QVBoxLayout* layout = new QVBoxLayout{this};
            layout->addWidget(dataWidget_);
            setLayout(layout);
        }

        void DataWidgetWrapper::setupForTransform(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId)
        {
            const std::string propertyTableName{childFrameId};
            dataWidget_->setEnabled(true);
            dataWidget_->setEditPattern(std::vector<std::string>{
                "../" + propertyTableName + "/translation/*",
                "../" + propertyTableName + "/rotation/*"
            });

            // setup config map
            configmaps::ConfigMap map;
            const envire::core::Transform& transformation = envireGraph_->getTransform(parentFrameId, childFrameId);
            //  translation
            configmaps::ConfigItem positionConfigItem;
            mars::utils::Vector positionVector = static_cast<mars::utils::Vector>(transformation.transform.translation);
            mars::utils::vectorToConfigItem(&positionConfigItem, &positionVector);
            map["translation"] = positionConfigItem;
            //  rotation quaternion
            configmaps::ConfigItem rotationConfigItem;
            mars::utils::Quaternion rotationTensor = static_cast<mars::utils::Quaternion>(transformation.transform.orientation);
            mars::utils::quaternionToConfigItem(&rotationConfigItem, &rotationTensor);
            map["rotation"] = rotationConfigItem;
            //  rotation euler
            configmaps::ConfigItem eulerConfigItem;
            mars::utils::sRotation eulerRotation = mars::utils::quaternionTosRotation(rotationTensor);
            eulerConfigItem["alpha"] = eulerRotation.alpha;
            eulerConfigItem["beta"] = eulerRotation.beta;
            eulerConfigItem["gamma"] = eulerRotation.gamma; 
            map["rotation"].appendMap(eulerConfigItem);

            dataWidget_->setConfigMap(propertyTableName, map);
        }

        void DataWidgetWrapper::slotSelectedItem(QString frameId, QString parentFrameId, NodeType nodeType)
        {
            dataWidget_->setDisabled(true);
            // tmp impl for debugging
            std::string text = frameId.toStdString();
            switch (nodeType)
            {
                case NodeType::kFrameNode:
                    setupForTransform(envire::core::FrameId{frameId.toStdString()}, envire::core::FrameId{parentFrameId.toStdString()});
                    text += " (frame node)";
                    break;
                case NodeType::kChildrenGroupNode:
                    text += " (children group node)";
                    break;
                case NodeType::kItemGroupNode:
                    text += " (item group node)";
                    break;
                case NodeType::kItemTypeGroupNode:
                    text += " (item type group node)";
                    break;
                case NodeType::kItemNode:
                    text += " (item node)";
                    break;
                default:
                    text += " (other node)";
            }
            std::cout << "Item in view selected: " << text << std::endl;
        }
    } // end namespace entity_view
} // end namespace mars