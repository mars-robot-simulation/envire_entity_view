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
        FrameTreeModel::FrameTreeModel(const envire::core::FrameId& rootFrameId, QObject* parent) :
            QAbstractItemModel(parent),
            envireGraph_(std::const_pointer_cast<const envire::core::EnvireGraph>(mars::interfaces::ControlCenter::envireGraph)),
            rootNode_(new FrameTreeNode(rootFrameId, nullptr))
        {
            setupModelFromGraph();
        }

        FrameTreeModel::~FrameTreeModel() 
        {
            if (rootNode_)
            {
                delete rootNode_;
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
        void FrameTreeModel::setupModelFromGraph()
        {
            // traverse graph
            auto root = envireGraph_->vertex(rootNode_->getFrameId());
            envireGraph_->breadthFirstSearch(root, boost::visitor(Visitor()));
        }
    } // end namespace entity_view
} // end namespace mars