#include "widgets.hpp"
#include <iostream>

// Estructura para almacenar callbacks
struct CallbackData {
    zend_fcall_info fci;
    zend_fcall_info_cache fcc;
    int widget_id;
    GtkWidget* widget;
};

static std::map<std::pair<int, std::string>, CallbackData*> callback_map;

static void generic_signal_callback(GtkWidget *widget, gpointer data) {
    CallbackData* callback_data = (CallbackData*)data;

    if (callback_data) {
        zval retval;
        zval params[1];  // Parámetro con el ID del widget

        // Preparar el parámetro
        ZVAL_LONG(&params[0], callback_data->widget_id);

        // Copiar la información de la función de llamada, evitando problemas de memoria
        zend_fcall_info fci_copy;
        zend_fcall_info_cache fcc_copy;

        // Inicializar copias con ceros
        memset(&fci_copy, 0, sizeof(zend_fcall_info));
        memset(&fcc_copy, 0, sizeof(zend_fcall_info_cache));

        // Copiar los valores desde la estructura original
        memcpy(&fci_copy, &callback_data->fci, sizeof(zend_fcall_info));
        memcpy(&fcc_copy, &callback_data->fcc, sizeof(zend_fcall_info_cache));

        // Configurar los argumentos para esta llamada
        fci_copy.retval = &retval;
        fci_copy.param_count = 1;
        fci_copy.params = params;
        fci_copy.named_params = NULL;

        // Llamar al callback PHP
        if (zend_call_function(&fci_copy, &fcc_copy) == SUCCESS) {
            zval_ptr_dtor(&retval);
        } else {
            // En caso de error, podríamos registrar un mensaje de error
            // php_error_docref(NULL, E_WARNING, "Error calling PHP callback for signal");
        }

        // Limpiar los parámetros
        zval_ptr_dtor(&params[0]);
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

char* get_label_text(int label_id) {
    WidgetNode* label_node = g_registry->getWidget(label_id);
    if (!label_node || !label_node->widget || !GTK_IS_LABEL(label_node->widget)) {
        return nullptr;
    }

    const char* text = gtk_label_get_text(GTK_LABEL(label_node->widget));
    if (!text) {
        return nullptr;
    }

    // Crear una copia del texto para que pueda ser usada por PHP
    return g_strdup(text);
}

bool set_label_text(int label_id, const char* text) {
    WidgetNode* label_node = g_registry->getWidget(label_id);
    if (!label_node || !label_node->widget || !GTK_IS_LABEL(label_node->widget)) {
        return false;
    }

    gtk_label_set_text(GTK_LABEL(label_node->widget), text);
    return true;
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

int create_radiobutton_in_group(int first_radio_id, const char* label) {
    WidgetNode* first_radio_node = g_registry->getWidget(first_radio_id);
    if (!first_radio_node || !first_radio_node->widget || !GTK_IS_RADIO_BUTTON(first_radio_node->widget)) {
        return -1;
    }

    GtkWidget* radiobutton = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(first_radio_node->widget), label);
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

int create_image_from_file(const char* filename) {
    GtkWidget* image = gtk_image_new_from_file(filename);
    if (image) {
        return g_registry->registerWidget(image, WidgetType::Image);
    }
    return -1;  // Indicar error
}

int create_image_from_resource(const char* resource_name) {
    GtkWidget* image = gtk_image_new_from_resource(resource_name);
    if (image) {
        return g_registry->registerWidget(image, WidgetType::Image);
    }
    return -1;  // Indicar error
}

int create_box(int orientation, int spacing) {
    GtkWidget* box = gtk_box_new((GtkOrientation)orientation, spacing);
    return g_registry->registerWidget(box, WidgetType::Box);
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

bool box_pack_end(int box_id, int widget_id, bool expand, bool fill, int padding) {
    WidgetNode* box = g_registry->getWidget(box_id);
    WidgetNode* widget = g_registry->getWidget(widget_id);

    if (box && widget && box->widget && widget->widget) {
        if (GTK_IS_BOX(box->widget)) {
            gtk_box_pack_end(GTK_BOX(box->widget), widget->widget, expand, fill, padding);
            return true;
        }
    }
    return false;
}

bool box_set_spacing(int box_id, int spacing) {
    WidgetNode* box = g_registry->getWidget(box_id);

    if (box && box->widget && GTK_IS_BOX(box->widget)) {
        gtk_box_set_spacing(GTK_BOX(box->widget), spacing);
        return true;
    }
    return false;
}

int box_get_spacing(int box_id) {
    WidgetNode* box = g_registry->getWidget(box_id);

    if (box && box->widget && GTK_IS_BOX(box->widget)) {
        return gtk_box_get_spacing(GTK_BOX(box->widget));
    }
    return -1;  // Indicar error si no es un box o no existe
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

void cleanup_callbacks_for_widget(int widget_id) {
    // Eliminar todos los callbacks asociados a este widget
    for (auto it = callback_map.begin(); it != callback_map.end();) {
        if (it->first.first == widget_id) {
            CallbackData* data = it->second;
            // Liberar recursos del callback
            if (data) {
                // Limpiar la información de la función callable
                if (data->fci.size > 0) {
                    zend_fcall_info_cache *fcc = &data->fcc;
                    if (fcc->function_handler) {
                        // No liberamos directamente el handler, ya que es solo un puntero
                    }
                }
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
            delete data;
        }
    }
    callback_map.clear();
}

// Implementación corregida de conexión de eventos
bool php_gtk_signal_connect(int widget_id, const char* signal_name, zval* callback) {
    WidgetNode* widget_node = g_registry->getWidget(widget_id);
    if (!widget_node || !widget_node->widget) {
        return false;
    }

    // Verificar que el callback sea válido
    if (!callback) {
        return false;
    }

    // Crear estructura para almacenar el callback
    CallbackData* callback_data = new CallbackData();

    // Inicializar la estructura fci
    memset(&callback_data->fci, 0, sizeof(zend_fcall_info));
    callback_data->fci.size = sizeof(zend_fcall_info);
    callback_data->fci.object = NULL;

    // Inicializar la estructura fcc
    memset(&callback_data->fcc, 0, sizeof(zend_fcall_info_cache));

    // Inicializar la información de la función callable
    if (zend_fcall_info_init(callback, 0, &callback_data->fci, &callback_data->fcc, NULL, NULL) != SUCCESS) {
        delete callback_data;
        return false;
    }

    callback_data->widget_id = widget_id;
    callback_data->widget = widget_node->widget;

    // Almacenar el callback
    std::pair<int, std::string> key(widget_id, std::string(signal_name));
    callback_map[key] = callback_data;

    // Conectar la señal GTK
    g_signal_connect_data(
        widget_node->widget,
        signal_name,
        G_CALLBACK(generic_signal_callback),
        callback_data,
        NULL,
        (GConnectFlags)0
    );

    return true;
}