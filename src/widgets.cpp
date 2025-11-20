#include "widgets.hpp"
#include <iostream>

// Estructura para almacenar callbacks
struct CallbackData {
    zval php_callback;  // Mantener una copia del callback PHP
    int widget_id;
    GtkWidget* widget;
};

static std::map<std::pair<int, std::string>, CallbackData*> callback_map;

static void generic_signal_callback(GtkWidget *widget, gpointer data) {
    CallbackData* callback_data = (CallbackData*)data;

    if (!callback_data) {
        return;
    }

    zval retval;
    zval params[1];  // Parámetro con el ID del widget

    // Preparar el parámetro
    ZVAL_LONG(&params[0], callback_data->widget_id);

    zend_fcall_info fci;
    zend_fcall_info_cache fcc;

    // Inicializar la estructura fcall_info
    memset(&fci, 0, sizeof(zend_fcall_info));
    fci.size = sizeof(zend_fcall_info);
    fci.object = NULL;
    fci.retval = &retval;
    fci.param_count = 1;  // Un parámetro: el ID del widget
    fci.params = params;
    fci.named_params = NULL;

    // Inicializar la cache - hacerlo de nuevo en el momento de la llamada
    if (zend_fcall_info_init(&callback_data->php_callback, 0, &fci, &fcc, NULL, NULL) != SUCCESS) {
        zval_ptr_dtor(&params[0]);
        return;
    }

    // Llamar al callback PHP
    if (zend_call_function(&fci, &fcc) == SUCCESS) {
        zval_ptr_dtor(&retval);
    }

    // Limpiar los parámetros
    zval_ptr_dtor(&params[0]);
}

// Función para liberar la memoria del CallbackData
static void destroy_callback_data(gpointer data, GClosure *closure) {
    CallbackData* callback_data = (CallbackData*)data;
    if (callback_data) {
        zval_ptr_dtor(&callback_data->php_callback);
        delete callback_data;
    }
}

int create_window(const char* title, int width, int height) {
    GtkWidget* window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), title);
    gtk_window_set_default_size(GTK_WINDOW(window), width, height);
    
    // Conectar evento de cierre
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    return g_registry->registerWidget(window, WidgetType::Window);
}

int create_button(const char* label) {
    GtkWidget* button = gtk_button_new_with_label(label);
    return g_registry->registerWidget(button, WidgetType::Button);
}

int create_entry() {
    GtkWidget* entry = gtk_entry_new();
    return g_registry->registerWidget(entry, WidgetType::Entry);
}

int create_textview() {
    GtkWidget* textview = gtk_text_view_new();
    return g_registry->registerWidget(textview, WidgetType::TextView);
}

int create_grid(int rows, int cols) {
    GtkWidget* grid = gtk_grid_new();
    int grid_id = g_registry->registerWidget(grid, WidgetType::Grid);
    return grid_id;
}

int create_label(const char* text) {
    GtkWidget* label = gtk_label_new(text);
    return g_registry->registerWidget(label, WidgetType::Label);
}

int create_combobox() {
    GtkWidget* combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), "Selecciona una opción...");
    return g_registry->registerWidget(combo, WidgetType::ComboBox);
}

int create_checkbox(const char* label) {
    GtkWidget* checkbox = gtk_check_button_new_with_label(label);
    return g_registry->registerWidget(checkbox, WidgetType::CheckButton);
}

int create_radiobutton(const char* label) {
    GtkWidget* radiobutton = gtk_radio_button_new_with_label(NULL, label);
    return g_registry->registerWidget(radiobutton, WidgetType::RadioButton);
}

int create_spinbutton() {
    GtkWidget* spin = gtk_spin_button_new_with_range(0, 100, 1);
    return g_registry->registerWidget(spin, WidgetType::SpinButton);
}

int create_progressbar() {
    GtkWidget* progress = gtk_progress_bar_new();
    return g_registry->registerWidget(progress, WidgetType::ProgressBar);
}

bool container_add(int container_id, int widget_id) {
    WidgetNode* container = g_registry->getWidget(container_id);
    WidgetNode* widget = g_registry->getWidget(widget_id);
    
    if (container && widget && container->widget && widget->widget) {
        if (GTK_IS_CONTAINER(container->widget)) {
            gtk_container_add(GTK_CONTAINER(container->widget), widget->widget);
            return true;
        }
    }
    return false;
}

bool box_pack_start(int box_id, int widget_id, bool expand, bool fill, int padding) {
    WidgetNode* box = g_registry->getWidget(box_id);
    WidgetNode* widget = g_registry->getWidget(widget_id);
    
    if (box && widget && box->widget && widget->widget) {
        if (GTK_IS_BOX(box->widget)) {
            gtk_box_pack_start(GTK_BOX(box->widget), widget->widget, expand, fill, padding);
            return true;
        }
    }
    return false;
}

bool grid_attach(int grid_id, int widget_id, int left, int top, int width, int height) {
    WidgetNode* grid = g_registry->getWidget(grid_id);
    WidgetNode* widget = g_registry->getWidget(widget_id);
    
    if (grid && widget && grid->widget && widget->widget) {
        if (GTK_IS_GRID(grid->widget)) {
            gtk_grid_attach(GTK_GRID(grid->widget), widget->widget, left, top, width, height);
            return true;
        }
    }
    return false;
}

bool entry_set_text(int entry_id, const char* text) {
    WidgetNode* entry = g_registry->getWidget(entry_id);
    if (entry && entry->widget && GTK_IS_ENTRY(entry->widget)) {
        gtk_entry_set_text(GTK_ENTRY(entry->widget), text);
        return true;
    }
    return false;
}

char* entry_get_text(int entry_id) {
    WidgetNode* entry = g_registry->getWidget(entry_id);
    if (entry && entry->widget && GTK_IS_ENTRY(entry->widget)) {
        const gchar* text = gtk_entry_get_text(GTK_ENTRY(entry->widget));
        if (text) {
            return g_strdup(text);
        }
    }
    return nullptr;
}

bool textview_set_text(int textview_id, const char* text) {
    WidgetNode* textview = g_registry->getWidget(textview_id);
    if (textview && textview->widget && GTK_IS_TEXT_VIEW(textview->widget)) {
        GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(textview->widget));
        gtk_text_buffer_set_text(buffer, text, -1);
        return true;
    }
    return false;
}

char* textview_get_text(int textview_id) {
    WidgetNode* textview = g_registry->getWidget(textview_id);
    if (textview && textview->widget && GTK_IS_TEXT_VIEW(textview->widget)) {
        GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(textview->widget));
        GtkTextIter start, end;
        gtk_text_buffer_get_start_iter(buffer, &start);
        gtk_text_buffer_get_end_iter(buffer, &end);
        gchar* text = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);
        return text; // El llamador debe liberar con g_free
    }
    return nullptr;
}

// Funciones para combobox
bool combobox_add_item(int combo_id, const char* item) {
    WidgetNode* combo = g_registry->getWidget(combo_id);
    if (combo && combo->widget && GTK_IS_COMBO_BOX(combo->widget)) {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo->widget), item);
        return true;
    }
    return false;
}

bool combobox_set_active(int combo_id, int index) {
    WidgetNode* combo = g_registry->getWidget(combo_id);
    if (combo && combo->widget && GTK_IS_COMBO_BOX(combo->widget)) {
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo->widget), index);
        return true;
    }
    return false;
}

int combobox_get_active(int combo_id) {
    WidgetNode* combo = g_registry->getWidget(combo_id);
    if (combo && combo->widget && GTK_IS_COMBO_BOX(combo->widget)) {
        return gtk_combo_box_get_active(GTK_COMBO_BOX(combo->widget));
    }
    return -1;
}

char* combobox_get_active_text(int combo_id) {
    WidgetNode* combo = g_registry->getWidget(combo_id);
    if (combo && combo->widget && GTK_IS_COMBO_BOX(combo->widget)) {
        gchar* active_text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo->widget));
        return active_text; // El llamador debe liberar con g_free
    }
    return nullptr;
}

// Funciones para checkbox
bool checkbox_set_active(int check_id, bool active) {
    WidgetNode* check = g_registry->getWidget(check_id);
    if (check && check->widget && GTK_IS_CHECK_BUTTON(check->widget)) {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check->widget), active);
        return true;
    }
    return false;
}

bool checkbox_get_active(int check_id) {
    WidgetNode* check = g_registry->getWidget(check_id);
    if (check && check->widget && GTK_IS_CHECK_BUTTON(check->widget)) {
        return gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check->widget));
    }
    return false;
}

// Funciones para radiobutton
bool radiobutton_set_active(int radio_id, bool active) {
    WidgetNode* radio = g_registry->getWidget(radio_id);
    if (radio && radio->widget && GTK_IS_RADIO_BUTTON(radio->widget)) {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio->widget), active);
        return true;
    }
    return false;
}

bool radiobutton_get_active(int radio_id) {
    WidgetNode* radio = g_registry->getWidget(radio_id);
    if (radio && radio->widget && GTK_IS_RADIO_BUTTON(radio->widget)) {
        return gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio->widget));
    }
    return false;
}

// Funciones para spinbutton
bool spinbutton_set_value(int spin_id, double value) {
    WidgetNode* spin = g_registry->getWidget(spin_id);
    if (spin && spin->widget && GTK_IS_SPIN_BUTTON(spin->widget)) {
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin->widget), value);
        return true;
    }
    return false;
}

double spinbutton_get_value(int spin_id) {
    WidgetNode* spin = g_registry->getWidget(spin_id);
    if (spin && spin->widget && GTK_IS_SPIN_BUTTON(spin->widget)) {
        return gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin->widget));
    }
    return 0.0;
}

// Funciones para progressbar
bool progressbar_set_fraction(int progress_id, double fraction) {
    WidgetNode* progress = g_registry->getWidget(progress_id);
    if (progress && progress->widget && GTK_IS_PROGRESS_BAR(progress->widget)) {
        gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress->widget), fraction);
        return true;
    }
    return false;
}

double progressbar_get_fraction(int progress_id) {
    WidgetNode* progress = g_registry->getWidget(progress_id);
    if (progress && progress->widget && GTK_IS_PROGRESS_BAR(progress->widget)) {
        return gtk_progress_bar_get_fraction(GTK_PROGRESS_BAR(progress->widget));
    }
    return 0.0;
}

static void cleanup_callbacks_for_widget(int widget_id) {
    // Eliminar todos los callbacks asociados a este widget
    for (auto it = callback_map.begin(); it != callback_map.end();) {
        if (it->first.first == widget_id) {
            CallbackData* data = it->second;
            // Liberar recursos del callback
            if (data) {
                // Limpiar el zval que almacena el callback PHP
                zval_ptr_dtor(&data->php_callback);
                delete data;
            }
            it = callback_map.erase(it);
        } else {
            ++it;
        }
    }
}

static gboolean widget_destroy_callback(GtkWidget *widget, gpointer user_data) {
    int widget_id = GPOINTER_TO_INT(user_data);
    cleanup_callbacks_for_widget(widget_id);
    return FALSE;
}

bool widget_show(int widget_id) {
    WidgetNode* widget = g_registry->getWidget(widget_id);
    if (widget && widget->widget) {
        // Conectar señal de destrucción para limpiar callbacks
        g_signal_connect(G_OBJECT(widget->widget), "destroy",
                        G_CALLBACK(widget_destroy_callback),
                        GINT_TO_POINTER(widget_id));

        gtk_widget_show_all(widget->widget);
        return true;
    }
    return false;
}

void show_message_dialog(GtkWidget* parent, const char* message) {
    GtkWidget* dialog = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "%s", message
    );
    
    gtk_window_set_title(GTK_WINDOW(dialog), "Mensaje");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void start_main_loop() {
    gtk_main();
}
void cleanup_all_callbacks() {
    for (auto& pair : callback_map) {
        CallbackData* data = pair.second;
        if (data) {
            zval_ptr_dtor(&data->php_callback);
            delete data;
        }
    }
    callback_map.clear();
}
        }
    }
    callback_map.clear();
    id_callback_map.clear();
}

// Implementación corregida de conexión de eventos
bool php_gtk_signal_connect(int widget_id, const char* signal_name, zval* callback) {
    WidgetNode* widget_node = g_registry->getWidget(widget_id);
    if (!widget_node || !widget_node->widget) {
        return false;
    }

    // Verificar que el callback sea válido
    if (!callback || !zend_is_callable(callback, 0, NULL)) {
        return false;
    }

    // Crear estructura para almacenar el callback
    CallbackData* callback_data = new CallbackData();

    // Copiar el callback PHP para mantenerlo durante la vida del widget
    ZVAL_COPY(&callback_data->php_callback, callback);
    callback_data->widget_id = widget_id;
    callback_data->widget = widget_node->widget;

    id_callback_map[callback_id] = callback_data;

    // También almacenar en el mapeo original para limpieza
    std::pair<int, std::string> key(widget_id, std::string(signal_name));
    callback_map[key] = callback_data;

    // Conectar la señal GTK usando g_signal_connect_data con la función de destrucción
    g_signal_connect_data(
        widget_node->widget,
        signal_name,
        G_CALLBACK(generic_signal_callback),
        callback_data,
        (GClosureNotify)destroy_callback_data,  // Limpieza automática de memoria
        (GConnectFlags)0
    );
        (GConnectFlags)0
    );

    return true;
}