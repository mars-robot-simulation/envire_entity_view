/**
 * \file FrameTreeModel.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QAbstractItemModel>
#include <envire_core/items/ItemBase.hpp>
#include <envire_core/graph/EnvireGraph.hpp>
#include <mars_interfaces/sim/ControlCenter.h>

#include "FrameTreeNode.hpp"


namespace mars
{
    namespace entity_view
    {
        class FrameTreeModel : public QAbstractItemModel
        {
        public:
            FrameTreeModel(const envire::core::FrameId& rootFrameId, QObject* parent = nullptr);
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
        private:
            void setupModelFromGraph();

            std::shared_ptr<const envire::core::EnvireGraph> envireGraph_;
            FrameTreeNode* rootNode_;
        };
    } // end namespace entity_view
} // end namespace mars