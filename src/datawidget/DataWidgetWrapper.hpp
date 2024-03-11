/**
 * \file DataWidgetWrapper.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>

#include <mars/config_map_gui/DataWidget.h>
#include <mars/cfg_manager/CFGManagerInterface.h>

#include <envire_core/graph/EnvireGraph.hpp>
#include <envire_core/items/Item.hpp>
#include <envire_core/items/Frame.hpp>
#include <envire_core/items/Transform.hpp>

#include <mars_interfaces/core_objects_exchange.h>
#include <mars_interfaces/sim/AbsolutePose.hpp>
#include <mars_interfaces/sim/PhysicsInterface.h>
#include <mars_interfaces/sim/ControlCenter.h>
#include <mars_interfaces/sim/DynamicObject.hpp>

#include <mars_utils/mathUtils.h>
#include <mars_utils/misc.h>
#include <configmaps/ConfigData.h>

#include "frametree/FrameTreeNode.hpp" // NodeType
#include "ConfigItemHelper.hpp"


namespace mars
{
    namespace entity_view
    {
        namespace constants
        {
            extern const char* kLocalCoordinateGroupName;
            extern const char* kGlobalCoordinateGroupName;
            extern const char* kLocalPositionName;
            extern const char* kGlobalPositionName;
        } // end namespace constants

        class DataWidgetWrapper : public QWidget
        {
            Q_OBJECT
        public:
            DataWidgetWrapper(QWidget* parent, mars::interfaces::ControlCenter* controlCenter);
            virtual ~DataWidgetWrapper() = default;

            // --- rule of five ---
            DataWidgetWrapper(const DataWidgetWrapper&) = delete;
            void operator=(const DataWidgetWrapper&) = delete;
            DataWidgetWrapper(DataWidgetWrapper&&) = delete;
            void operator=(DataWidgetWrapper&&) = delete;
        private:
            /// methods
            // Getter
            envire::core::ItemBase::Ptr getItem(const envire::core::FrameId& frameId, std::type_index itemType, boost::uuids::uuid itemUUID);
            mars::interfaces::AbsolutePose* getAbsolutePose(const envire::core::FrameId& frameId);
            std::shared_ptr<mars::interfaces::SubControlCenter> getSubControlCenter(const envire::core::FrameId& frameId);

            // frame related
            void setupDataWidgetForFrame(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId);
            configmaps::ConfigMap setupConfigMapForFrame(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId);
            void modifyForFrame(const std::string& name, const std::string& value);
            // graph transformations (should be factored out)
            void handleCoordinateModification(const std::string& name, const std::string& value, configmaps::ConfigMap& configMap);
            bool setTransformDynamic(const envire::core::FrameId& origin, const envire::core::FrameId& target, const base::Position& newTranslation, const base::Orientation& newRotation, bool local, bool rotate);
            void setLocalTranslationDynamic(const envire::core::FrameId& origin, const envire::core::FrameId& target, const base::Position& newTranslation, std::shared_ptr<mars::interfaces::DynamicObject> changedDynamicObject);
            void setLocalRotationDynamic(const envire::core::FrameId& origin, const envire::core::FrameId& target, const base::Orientation& newRotation, std::shared_ptr<mars::interfaces::DynamicObject> changedDynamicObject);
            void setGlobalTransformDynamic(const envire::core::FrameId& origin, const envire::core::FrameId& target, const base::Position& newTranslation, const base::Orientation& newRotation, std::shared_ptr<mars::interfaces::DynamicObject> changedDynamicObject, bool rotate);

            // item related
            void setupDataWidgetForItem(
                const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId, 
                boost::uuids::uuid itemUUID);
            configmaps::ConfigMap setupConfigMapForItem(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId, std::type_index itemType);
            void modifyForItem(const std::string& name, std::string& value, std::type_index itemType);
            template <class T>
            bool tryAppendingConfigMapForEnvireBaseType(const std::type_index& itemType, configmaps::ConfigMap& map)
            {
                if (itemType == std::type_index{typeid(envire::core::Item<T>)})
                {
                    T dataItem = reinterpret_cast<envire::core::Item<T>*>(currentItemPtr_.get())->getData();
                    map.append(dataItem.getFullConfigMap());
                    return true;
                }

                return false;
            }

            /// members
            // data interfaces
            std::shared_ptr<envire::core::EnvireGraph> envireGraph_;
            mars::interfaces::ControlCenter* controlCenter_;

            // gui components
            mars::config_map_gui::DataWidget* dataWidget_;
            QPushButton* refreshValuesButton_;

            // current gui state
            boost::optional<NodeType> currentNodeType_;
            boost::optional<std::string> currentNodeName_;
            boost::optional<std::type_index> currentItemType_;
            envire::core::ItemBase::Ptr currentItemPtr_;
        private slots:
            void slotSelectedItem(
                QString frameId, QString parentFrameId, NodeType nodeType, boost::optional<std::type_index> itemType, 
                boost::optional<boost::uuids::uuid> itemUUID, boost::optional<std::string> itemName);
            // @slotValueChanged: Will be triggered when DataWidget::valueChanged(std::string, std::string) is emitted
            void slotValueChanged(std::string name, std::string value);

            void slotRefreshValues();
        };
    } // end namespace entity_view
} // end namespace mars