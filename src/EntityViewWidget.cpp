/**
 * \file EntityViewWidget.cpp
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
#include "EntityViewWidget.hpp"

#include <QModelIndex>

// to be removed
#include <QSplitter>
#include <QVBoxLayout>
#include <iostream>

namespace mars
{    namespace entity_view
    {
        EntityViewWidget::EntityViewWidget(QWidget* parent, cfg_manager::CFGManagerInterface* cfg) : 
            mars::main_gui::BaseWidget(parent, cfg, "EntityViewWidget"),
            envireGraph_(std::const_pointer_cast<const envire::core::EnvireGraph>(mars::interfaces::ControlCenter::envireGraph)),
            frameTreeWidget_(new FrameTreeWidget{this}),
            dataWidget_(new mars::config_map_gui::DataWidget{nullptr, this, true})
        {
            dataWidget_->setDisabled(true);
            QObject::connect(frameTreeWidget_, SIGNAL(signalSelectedItem(QString, QString, NodeType)), this, SLOT(slotSelectedItem(QString, QString, NodeType)));

            QSplitter* splitter = new QSplitter(this);
            splitter->addWidget(frameTreeWidget_);
            splitter->addWidget(dataWidget_);
            
            QVBoxLayout* layout = new QVBoxLayout(this);
            layout->addWidget(splitter);
            setLayout(layout);
        }

        void EntityViewWidget::slotSelectedItem(QString frameId, QString parentFrameId, NodeType nodeType)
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