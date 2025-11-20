#ifndef PHP_GTK_CORE_HPP
#define PHP_GTK_CORE_HPP

#include <gtk/gtk.h>
#include <php.h>
#include <map>
#include <string>

// Enumeración de tipos de widgets
enum class WidgetType {
    Window,
    Button,
    Entry,
    TextView,
    Grid,
    Label,
    Box,
    Container,
    ComboBox,
    CheckButton,
    RadioButton,
    SpinButton,
    ProgressBar,
    Image
};

// Estructura para almacenar widgets
struct WidgetNode {
    GtkWidget* widget;
    WidgetType type;
    std::map<std::string, gpointer> properties;
    
    WidgetNode() : widget(nullptr), type(WidgetType::Container) {}
};

// Clase principal de gestión de widgets
class WidgetRegistry {
private:
    std::map<int, WidgetNode> widgets;
    int next_id = 0;
    
public:
    int registerWidget(GtkWidget* widget, WidgetType type);
    WidgetNode* getWidget(int id);
    bool removeWidget(int id);
    WidgetType getType(int id);
    
    // Configurar propiedades
    void setProperty(int id, const std::string& key, gpointer value);
    gpointer getProperty(int id, const std::string& key);
};

// Instancia global
extern WidgetRegistry* g_registry;

// Inicialización
void init_gtk_bridge();
void cleanup_gtk_bridge();

#endif