#ifndef PHP_GTK_WIDGETS_HPP
#define PHP_GTK_WIDGETS_HPP

#include "core.hpp"

// Estructura para almacenar callbacks de PHP
struct PhpCallbackData {
    zval php_callback;
    int widget_id;
    GtkWidget* widget;
    zend_object* calling_obj;
};

// Creación de widgets
int create_window(const char* title, int width, int height);
int create_button(const char* label);
int create_entry();
int create_textview();
int create_grid(int rows, int cols);
int create_label(const char* text);
char* get_label_text(int label_id);
bool set_label_text(int label_id, const char* text);
int create_combobox();
int create_checkbox(const char* label);
int create_radiobutton(const char* label);
int create_radiobutton_in_group(int first_radio_id, const char* label);
int create_spinbutton();
int create_progressbar();
int create_box(int orientation, int spacing);
int create_image_from_file(const char* filename);
int create_image_from_resource(const char* resource_name);
bool box_pack_start(int box_id, int widget_id, bool expand, bool fill, int padding);
bool box_pack_end(int box_id, int widget_id, bool expand, bool fill, int padding);
bool box_set_spacing(int box_id, int spacing);
int box_get_spacing(int box_id);

// Operaciones con contenedores
bool container_add(int container_id, int widget_id);
bool box_pack_start(int box_id, int widget_id, bool expand = true, bool fill = true, int padding = 0);
bool grid_attach(int grid_id, int widget_id, int left, int top, int width, int height);

// Manipulación de propiedades
bool entry_set_text(int entry_id, const char* text);
char* entry_get_text(int entry_id);
bool textview_set_text(int textview_id, const char* text);
char* textview_get_text(int textview_id);
bool combobox_add_item(int combo_id, const char* item);
bool combobox_set_active(int combo_id, int index);
int combobox_get_active(int combo_id);
char* combobox_get_active_text(int combo_id);
bool checkbox_set_active(int check_id, bool active);
bool checkbox_get_active(int check_id);
bool radiobutton_set_active(int radio_id, bool active);
bool radiobutton_get_active(int radio_id);
bool spinbutton_set_value(int spin_id, double value);
double spinbutton_get_value(int spin_id);
bool progressbar_set_fraction(int progress_id, double fraction);
double progressbar_get_fraction(int progress_id);

// Visualización
bool widget_show(int widget_id);
void start_main_loop();

// Función para messagebox
void show_message_dialog(GtkWidget* parent, const char* message);

// Función para conexión de eventos
bool php_gtk_signal_connect(int widget_id, const char* signal_name, zval* callback);

// Funciones para limpieza de callbacks (necesarias para la conexión entre módulos)
void cleanup_callbacks_for_widget(int widget_id);
void cleanup_all_callbacks();

#endif