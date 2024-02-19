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

namespace mars
{    namespace entity_view
    {
        EntityViewWidget::EntityViewWidget(QWidget* parent, cfg_manager::CFGManagerInterface* cfg) : 
            mars::main_gui::BaseWidget(parent, cfg, "EntityViewWidget"),
            frameTreeView_(new FrameTreeView(parent)),
            frameTreeModel_(new FrameTreeModel(envire::core::FrameId{"world"}, parent)),
            detailWidgetPlaceholder_(new QLabel(parent)),
            updateViewButton_(new QPushButton("Update view", parent))
        {
            frameTreeView_->setHeaderHidden(true);
            frameTreeView_->setModel(frameTreeModel_);
            // Expand root node
            frameTreeView_->setExpanded(frameTreeModel_->index(0,0,QModelIndex{}), true);

            QObject::connect(frameTreeView_, SIGNAL(signalSelectedItem(QString, NodeType)), this, SLOT(slotFrameTreeViewSelectionChanged(QString, NodeType)));
            QObject::connect(updateViewButton_, SIGNAL(clicked()), frameTreeModel_, SLOT(slotRebuildTree()));

            QSplitter* splitter = new QSplitter(parent);
            splitter->addWidget(frameTreeView_);
            splitter->addWidget(detailWidgetPlaceholder_);

            QVBoxLayout* layout = new QVBoxLayout(parent);
            layout->addWidget(splitter);
            layout->addWidget(updateViewButton_);
            setLayout(layout);
        }

        void EntityViewWidget::slotFrameTreeViewSelectionChanged(const QString& frameId, NodeType nodeType)
        {
            // tmp impl for debugging
            QString text{frameId};
            switch (nodeType)
            {
                case NodeType::kFrameNode:
                    text += " (frame node)";
                    break;
                case NodeType::kTransformationNode:
                    text += " (transformation node)";
                    break;
                case NodeType::kChildrenGroupNode:
                    text += " (children group node)";
                    break;
                case NodeType::kDataItemGroupNode:
                    text += " (data item group node)";
                    break;
                case NodeType::kDataItemNode:
                    text += " (data item node)";
                    break;
                default:
                    text += " (other node)";
            }
            detailWidgetPlaceholder_->setText(text);
        }
    } // end namespace entity_view
} // end namespace mars