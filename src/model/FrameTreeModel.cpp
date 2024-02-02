#include "FrameTreeModel.hpp"

namespace mars
{
    namespace entity_view
    {
        FrameTreeModel::FrameTreeModel(QObject* parent, std::shared_ptr<envire::core::TreeView> treeViewOnEnvireGraph) : 
            QAbstractItemModel(parent),
            root_(new FrameTreeNode)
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
            LOG_WARN("setting up model from graph at %x", &treeViewOnEnvireGraph);

            // setup model from graph
        }
    } // end namespace entity_view
} // end namespace mars