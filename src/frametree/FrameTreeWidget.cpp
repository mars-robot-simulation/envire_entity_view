/**
 * \file FrameTreeWidget.cpp
 * \author Julian Liersch
 *
 */

#include "FrameTreeWidget.hpp"

#include <mars_interfaces/MARSDefs.h>


namespace mars
{
    namespace entity_view
    {
        FrameTreeWidget::FrameTreeWidget(QWidget* parent) :
            QWidget(parent),
            frameTreeView_(new FrameTreeView{this}),
            frameTreeModel_(new FrameTreeModel{envire::core::FrameId{SIM_CENTER_FRAME_NAME}, this}),
            updateViewButton_(new QPushButton{"Update view", this})
        {
            frameTreeView_->setHeaderHidden(true);
            frameTreeView_->setModel(frameTreeModel_);
            // Expand root node
            frameTreeView_->setExpanded(frameTreeModel_->index(0,0,QModelIndex{}), true);

            QObject::connect(updateViewButton_, SIGNAL(clicked()), frameTreeModel_, SLOT(slotRebuildTree()));
            QObject::connect(
                frameTreeView_, SIGNAL(signalSelectedItem(
                    QString, QString, NodeType, boost::optional<std::type_index>, 
                    boost::optional<boost::uuids::uuid>, boost::optional<std::string>)), 
                this, SLOT(slotSelectedItem(
                    QString, QString, NodeType, boost::optional<std::type_index>, 
                    boost::optional<boost::uuids::uuid>, boost::optional<std::string>)));

            QVBoxLayout* layout = new QVBoxLayout(this);
            layout->addWidget(frameTreeView_);
            layout->addWidget(updateViewButton_);
            setLayout(layout);
        }

        void FrameTreeWidget::reset()
        {
            if (frameTreeModel_)
            {
                frameTreeModel_->slotRebuildTree();
            }
        }

        void FrameTreeWidget::slotSelectedItem(
            const QString frameId, const QString parentFrameId, NodeType nodeType, boost::optional<std::type_index> itemType,
            boost::optional<boost::uuids::uuid> itemUUID, boost::optional<std::string> itemName)
        {
            emit signalSelectedItem(frameId, parentFrameId, nodeType, itemType, itemUUID, itemName);
        }
    } // end namespace entity_view
} // end namespace mars