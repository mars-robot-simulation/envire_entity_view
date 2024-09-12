/**
 * \file EntityView.cpp
 * \author Julian Liersch
 *
 */

/* Conventions:
 *   - always use braces
 *   - braces start in new line
 *   - indent with four spaces
 */
#include "EntityView.hpp"


namespace mars
{
    namespace entity_view
    {
        EntityView::EntityView(lib_manager::LibManager* theManager) :
            mars::interfaces::MarsPluginTemplateGUI(theManager, "entity_view"),
            mars::main_gui::MenuInterface(),
            entityViewWidget_{nullptr}
        {
            getLibrary("cfg_manager", cfg_);
            getLibrary("main_gui", mainGui_);

            assert(cfg_ != nullptr);
            assert(mainGui_ != nullptr);
        }

        void EntityView::init()
        {
            setupGUI();
        }

        void EntityView::reset()
        {
            if (entityViewWidget_)
            {
                entityViewWidget_->reset();
            }
        }

        EntityView::~EntityView()
        {
            // TODO: Remove menu actions.
            // mainGui_->removeMenuAction("../Edit/Entity Viewer", 0, this);
            // mainGui_->removeMenuAction("../Edit/", 0, NULL, 0, "", 0, -1);

            if(mainGui_)
            {
                libManager->releaseLibrary(mainGui_->getLibName());
                mainGui_ = nullptr;
            }
            if(cfg_)
            {
                libManager->releaseLibrary(cfg_->getLibName());
                cfg_ = nullptr;
            }
        }

        void EntityView::menuAction(int action, bool checked)
        {
            // widget not ready? Create!
            if(!entityViewWidget_)
            {
                // NOTE: Parent will be set inside main_gui::MyQDockWidget
                entityViewWidget_ = new EntityViewWidget{nullptr, cfg_, control};
            }

            // Toggle docking of widget
            if (entityViewWidget_->isHidden())
            {
                mainGui_->addDockWidget(entityViewWidget_, 0);
                entityViewWidget_->show();
            }
            else
            {
                entityViewWidget_->hide();
                mainGui_->removeDockWidget(entityViewWidget_, 0);
                entityViewWidget_ = nullptr;
            }
        }

        void EntityView::setupGUI()
        {
            mainGui_->addGenericMenuAction("../Edit/", 0, NULL, 0, "", 0, -1);
            mainGui_->addGenericMenuAction("../Edit/Entity Viewer", 0, this);
        }

    } // end namespace entity_view
} // end namespace mars

DESTROY_LIB(mars::entity_view::EntityView);
CREATE_LIB(mars::entity_view::EntityView);
