/**
 * \file EntityView.hpp
 * \author Julian Liersch
 * \brief Base class of the library. Enables accessing a view showing the entities 
 *          present the current EnviRe environment from main_gui.
 *
 */

#pragma once
#include <lib_manager/LibInterface.hpp>
#include <lib_manager/LibManager.hpp>
#include <mars/main_gui/GuiInterface.h>
#include <iostream>
#include <mars_interfaces/Logging.hpp>


namespace mars
{
    namespace entity_view
    {
        class EntityView :  public lib_manager::LibInterface,
                            public main_gui::MenuInterface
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

            // --- MenuInterface ---
            virtual void menuAction(int action, bool checked);

        private:
            void setupGUI();
        };

    } // end namespace entity_view
} // end namepsace mars