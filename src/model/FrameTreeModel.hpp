/**
 * \file EntityViewWidget.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */

#pragma once
#include <QAbstractItemModel>
#include <envire_core/graph/TreeView.hpp>
#include <mars_interfaces/Logging.hpp>

#include "FrameTreeNode.hpp"

namespace mars
{
    namespace entity_view
    {
        class FrameTreeModel : public QAbstractItemModel
        {
        public:
            FrameTreeModel(QObject* parent = nullptr, std::shared_ptr<envire::core::TreeView> treeViewOnEnvireGraph = nullptr);
            virtual ~FrameTreeModel();

            // --- rule of five ---
            FrameTreeModel(const FrameTreeModel&) = delete;
            void operator=(const FrameTreeModel&) = delete;
            FrameTreeModel(FrameTreeModel&&) = delete;
            void operator=(FrameTreeModel&&) = delete;

            // --- QAbstractItemModel ---
            QVariant data(const QModelIndex& index, int role) const override;
            QModelIndex index(int row, int column, const QModelIndex& parent=QModelIndex()) const override;
            QModelIndex parent(const QModelIndex& index) const override;
            int rowCount(const QModelIndex& parent) const;
            int columnCount(const QModelIndex& parent) const;
            QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

            // --- other ---
            void setupFromGraph(const std::shared_ptr<const envire::core::TreeView> treeViewOnEnvireGraph);
        private:
            FrameTreeNode* root_;
        };    
    } // end namespace entity_view
} // end namespace mars