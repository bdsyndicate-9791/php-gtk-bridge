#include "core.hpp"
#include "widgets.hpp"
#include <iostream>

WidgetRegistry* g_registry = nullptr;

int WidgetRegistry::registerWidget(GtkWidget* widget, WidgetType type) {
    WidgetNode node;
    node.widget = widget;
    node.type = type;
    
    int id = next_id++;
    widgets[id] = node;
    
    return id;
}

WidgetNode* WidgetRegistry::getWidget(int id) {
    auto it = widgets.find(id);
    if (it != widgets.end()) {
        return &it->second;
    }
    return nullptr;
}

bool WidgetRegistry::removeWidget(int id) {
    auto it = widgets.find(id);
    if (it != widgets.end()) {
        // Limpiar los callbacks asociados a este widget antes de eliminarlo
        cleanup_callbacks_for_widget(id);
    }
    return widgets.erase(id) > 0;
}

WidgetType WidgetRegistry::getType(int id) {
    auto it = widgets.find(id);
    if (it != widgets.end()) {
        return it->second.type;
    }
    return WidgetType::Container;
}

void WidgetRegistry::setProperty(int id, const std::string& key, gpointer value) {
    auto it = widgets.find(id);
    if (it != widgets.end()) {
        it->second.properties[key] = value;
    }
}

gpointer WidgetRegistry::getProperty(int id, const std::string& key) {
    auto it = widgets.find(id);
    if (it != widgets.end()) {
        auto prop_it = it->second.properties.find(key);
        if (prop_it != it->second.properties.end()) {
            return prop_it->second;
        }
    }
    return nullptr;
}

void init_gtk_bridge() {
    if (!g_registry) {
        g_registry = new WidgetRegistry();
        
        // Inicializar GTK
        static bool gtk_initialized = false;
        if (!gtk_initialized) {
            int argc = 0;
            char** argv = NULL;
            gtk_init(&argc, &argv);
            gtk_initialized = true;
        }
    }
}

void cleanup_gtk_bridge() {
    if (g_registry) {
        // Limpiar todos los callbacks antes de destruir el registro
        cleanup_all_callbacks();

        delete g_registry;
        g_registry = nullptr;
    }
}