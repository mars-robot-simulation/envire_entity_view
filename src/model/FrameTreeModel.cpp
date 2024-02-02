/**
 * \file FrameTreeModel.cpp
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
#include "FrameTreeModel.hpp"


namespace mars
{
    namespace entity_view
    {
        FrameTreeModel::FrameTreeModel(QObject* parent, std::shared_ptr<envire::core::TreeView> treeViewOnEnvireGraph) : 
            QAbstractItemModel(parent),
            root_(nullptr)
        {
            setupFromGraph(std::const_pointer_cast<const envire::core::TreeView>(treeViewOnEnvireGraph));
        }

        FrameTreeModel::~FrameTreeModel() 
        {
            if (root_)
            {
                delete root_;
            }
        }

        // --- QAbstractItemModel ---
        QVariant FrameTreeModel::data(const QModelIndex& index, int role) const
        {
            return QVariant();
        }

        QModelIndex FrameTreeModel::index(int row, int column, const QModelIndex& parent) const
        {
            return QModelIndex();
        }

        QModelIndex FrameTreeModel::parent(const QModelIndex& index) const
        {
            return QModelIndex();
        }
        
        int FrameTreeModel::rowCount(const QModelIndex& parent) const
        {
            return 0;
        }

        int FrameTreeModel::columnCount(const QModelIndex& parent) const
        {
            return 0;
        }

        QVariant FrameTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
        {
            return QVariant();
        }

        // --- other methods ---
        void FrameTreeModel::setupFromGraph(const std::shared_ptr<const envire::core::TreeView> treeViewOnEnvireGraph)
        {
            // setup model from graph
            root_ = new FrameTreeNode(nullptr);
            for(auto rel: treeViewOnEnvireGraph->tree)
            {
                root_->appendChild(new FrameTreeNode(root_));
            }

            LOG_INFO("number of nodes %s", std::to_string(root_->childrenCount()).c_str());
        }
    } // end namespace entity_view
} // end namespace mars