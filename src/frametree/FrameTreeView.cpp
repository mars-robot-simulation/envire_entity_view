/**
 * \file FrameTreeView.cpp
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
#include "FrameTreeView.hpp"
#include "FrameTreeNode.hpp"

#include <QItemSelection>


namespace mars
{
    namespace entity_view
    {
        FrameTreeView::FrameTreeView(QWidget* parent) :
            QTreeView(parent)
        {}

        void FrameTreeView::setModel(QAbstractItemModel* model)
        {
            QTreeView::setModel(model);
            QObject::connect(selectionModel(), SIGNAL(selectionChanged(QItemSelection, QItemSelection)),
                this, SLOT(emitSelectedItem()));
        }

        void FrameTreeView::emitSelectedItem()
        {
            QModelIndex currentIndex = selectionModel()->currentIndex();
            FrameTreeNode* selectedNode = static_cast<FrameTreeNode*>(currentIndex.internalPointer());

            const QString frameId = QString::fromStdString(static_cast<std::string>(selectedNode->getFrameId()));
            boost::optional<const envire::core::FrameId&> parentNodeFrameId = selectedNode->getParentFrameId();
            const QString parentFrameId = parentNodeFrameId.has_value() ? QString::fromStdString(static_cast<std::string>(*parentNodeFrameId)) : QString{frameId};
            NodeType nodeType = selectedNode->getNodeType();
            const boost::optional<std::type_index> itemType{selectedNode->getItemType()};
            const boost::optional<boost::uuids::uuid> itemUUID{selectedNode->getItemUUID()};
            const boost::optional<std::string> itemName{selectedNode->getItemName()};
            emit signalSelectedItem(frameId, parentFrameId, nodeType, itemType, itemUUID, itemName);
        }
    } // end namespace entity_view
} // end namespace mars