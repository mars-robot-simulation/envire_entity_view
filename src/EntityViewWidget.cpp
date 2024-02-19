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
#include <QHBoxLayout>


namespace mars
{    namespace entity_view
    {
        EntityViewWidget::EntityViewWidget(QWidget* parent, cfg_manager::CFGManagerInterface* cfg) : 
            mars::main_gui::BaseWidget(parent, cfg, "EntityViewWidget"),
            frameTreeView_(new FrameTreeView(parent)),
            frameTreeModel_(new FrameTreeModel(envire::core::FrameId{"world"}, parent)),
            tmp_(new QLabel(parent))
        {
            frameTreeView_->setHeaderHidden(true);
            frameTreeView_->setModel(frameTreeModel_);
            // Expand root node
            frameTreeView_->setExpanded(frameTreeModel_->index(0,0,QModelIndex{}), true);

            tmp_->setText("Hello world");
            QObject::connect(frameTreeView_, SIGNAL(signalSelectedItem(QString)), this, SLOT(slotFrameTreeViewSelectionChanged(QString)));

            QHBoxLayout* layout = new QHBoxLayout(parent);
            layout->addWidget(frameTreeView_);
            layout->addWidget(tmp_);
            setLayout(layout);
        }

        EntityViewWidget::~EntityViewWidget()
        {
            if (tmp_)
            {
                delete tmp_;
            }
            if (frameTreeView_)
            {
                delete frameTreeView_;
            }
            if (frameTreeModel_)
            {
                delete frameTreeModel_;
            }
        }

        void EntityViewWidget::slotFrameTreeViewSelectionChanged(const QString& tmp)
        {
            tmp_->setText(tmp);
        }
    } // end namespace entity_view
} // end namespace mars