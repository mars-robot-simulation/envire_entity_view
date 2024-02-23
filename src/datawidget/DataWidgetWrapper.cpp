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

        void DataWidgetWrapper::slotSelectedItem(QString frameId, QString parentFrameId, NodeType nodeType)
        {
            dataWidget_->setDisabled(true);
            // tmp impl for debugging
            std::string text = frameId.toStdString();
            switch (nodeType)
            {
                case NodeType::kFrameNode:
                    text += " (frame node)";
                    break;
                case NodeType::kTransformationNode:
                    {
                        dataWidget_->setEnabled(true);
                        const envire::core::Transform& transformation = 
                            envireGraph_->getTransform(
                                envire::core::FrameId{frameId.toStdString()}, 
                                envire::core::FrameId{parentFrameId.toStdString()});
                        std::cout << "Transform: " << transformation.toString() << std::endl;
                        text += " (transformation node)";
                    }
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