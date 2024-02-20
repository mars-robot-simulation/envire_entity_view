/**
 * \file FrameTreeModel.cpp
 * \author Julian Liersch
 * \brief Based on https://doc.qt.io/qt-6/qtwidgets-itemviews-simpletreemodel-example.html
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
#include "FrameTreeModel.hpp"

#include <QString>
#include <QFont>


namespace mars
{
    namespace entity_view
    {
        FrameTreeModel::FrameTreeModel(const envire::core::FrameId& rootFrameId, QObject* parent) :
            QAbstractItemModel(parent),
            envireGraph_(std::const_pointer_cast<const envire::core::EnvireGraph>(mars::interfaces::ControlCenter::envireGraph)),
            frameTree_(new FrameTree(rootFrameId))
        {
            setupModelFromGraph();
        }

        FrameTreeModel::~FrameTreeModel() 
        {
            if (frameTree_)
            {
                delete frameTree_;
            }
        }

        // --- QAbstractItemModel ---
        QVariant FrameTreeModel::data(const QModelIndex& index, int role) const
        {
            if (!index.isValid())
            {
                return QVariant{};
            }

            if (role == Qt::DisplayRole)
            {
                const FrameTreeNode* node = static_cast<const FrameTreeNode*>(index.internalPointer());
                return node->displayName();
            }
            else if (role == Qt::FontRole)
            {
                const FrameTreeNode* node = static_cast<const FrameTreeNode*>(index.internalPointer());
                QFont font;
                if (node->isFrame())
                {
                    font.setBold(true);
                }
                return font;
            }

            return QVariant{};
        }

        QModelIndex FrameTreeModel::index(int row, int column, const QModelIndex& parent) const
        {
            if (!hasIndex(row, column, parent))
            {
                return QModelIndex{};
            }

            if (!parent.isValid())
            {
                if (row == 0 && column == 0)
                {
                    return createIndex(0, 0, frameTree_->getRootNode());
                }

                return QModelIndex{};
            }

            FrameTreeNode* parentNode = static_cast<FrameTreeNode*>(parent.internalPointer());
            if (row < 0 || row >= parentNode->childrenCount())
            {
                return QModelIndex{};
            }

            FrameTreeNode* childNode = parentNode->child(row);
            if (!childNode)
            {
                return QModelIndex();
            }

            return createIndex(row, column, childNode);
        }

        QModelIndex FrameTreeModel::parent(const QModelIndex& index) const
        {
            if (!index.isValid())
            {
                return QModelIndex{};
            }

            FrameTreeNode* node = static_cast<FrameTreeNode*>(index.internalPointer());
            if (node->isRoot())
            {
                return QModelIndex{};
            }

            FrameTreeNode* parentNode = node->parent();
            return createIndex(parentNode->row(), 0, parentNode);
        }
        
        int FrameTreeModel::rowCount(const QModelIndex& parent) const
        {
            if (parent.column() > 0)
                return 0;

            if (!parent.isValid())
            {
                // child is root node which is unique
                return 1;
            }

            const FrameTreeNode* parentNode = static_cast<const FrameTreeNode*>(parent.internalPointer());
            return parentNode->childrenCount();
        }

        int FrameTreeModel::columnCount(const QModelIndex& parent) const
        {
            return 1;
        }

        QVariant FrameTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
        {
            return QVariant{};
        }

        // --- other methods ---
        void FrameTreeModel::setupModelFromGraph()
        {
            // traverse graph
            auto root = envireGraph_->vertex(frameTree_->getRootFrameId());
            envireGraph_->breadthFirstSearch(root, boost::visitor(FrameTreeBuilder(*frameTree_)));
        }

        // --- slots ---
        void FrameTreeModel::slotRebuildTree()
        {
            const envire::core::FrameId rootFrameId = frameTree_->getRootFrameId();

            // Reset model enclosure is required to ensure that old QModelIndex containing pointers 
            // to nodes which will be removed won't be used anymore.
            beginResetModel();
            delete frameTree_;
            frameTree_ = new FrameTree(rootFrameId);
            setupModelFromGraph();
            endResetModel();

            emit dataChanged(QModelIndex{}, QModelIndex{});
        }
    } // end namespace entity_view
} // end namespace mars