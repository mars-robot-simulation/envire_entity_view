/**
 * \file EntityView.hpp
 * \author Julian Liersch
 * \brief Base class of the library. Enables accessing a view showing the entities 
 *          present the current EnviRe environment from main_gui.
 *
 */
#pragma once

#include <lib_manager/LibManager.hpp>
#include <mars/cfg_manager/CFGManagerInterface.h>
#include <mars/main_gui/GuiInterface.h>

#include <mars_interfaces/sim/MarsPluginTemplateGUI.h>
#include <mars_interfaces/Logging.hpp>
#include <cassert>

#include "EntityViewWidget.hpp"


namespace mars
{
    namespace entity_view
    {
        class EntityView :  public mars::interfaces::MarsPluginTemplateGUI,
                            public mars::main_gui::MenuInterface
        {
        public:
            EntityView(lib_manager::LibManager* theManager);
            virtual ~EntityView();

            // --- rule of five ---
            EntityView(const EntityView&) = delete;
            void operator=(const EntityView&) = delete;
            EntityView(EntityView&&) = delete;
            void operator=(EntityView&&) = delete;

            // --- LibInterface ---
            int getLibVersion() const override {return 1;}
            const std::string getLibName() const override {return std::string("entity_view");}
            CREATE_MODULE_INFO();

            // --- MarsPluginTemplateGUI ---
            void init();
            void reset() {};
            void update(mars::interfaces::sReal time_ms) {};

            // --- MenuInterface ---
            virtual void menuAction(int action, bool checked);

        private:
            template <class T>
            void getLibrary(const std::string& libraryName, T*& outLibraryPtr)
            {
                outLibraryPtr = libManager->getLibraryAs<T>(libraryName);
                if (!outLibraryPtr)
                {
                    LOG_ERROR("EntityView could not get library \"%s\" from library manager.", libraryName.c_str());
                    return;
                }
            }
            void setupGUI();

            // library pointers
            main_gui::GuiInterface* mainGui_;
            cfg_manager::CFGManagerInterface* cfg_;

            EntityViewWidget* entityViewWidget_;
        };

    } // end namespace entity_view
} // end namepsace mars