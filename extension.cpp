extern "C" {
#include <php.h>
#include <zend_exceptions.h>
}

#include "widgets.hpp"

// Inicializar la biblioteca
PHP_FUNCTION(php_gtk_init) {
    init_gtk_bridge();
    RETURN_TRUE;
}

// Crear widgets
PHP_FUNCTION(php_gtk_window_new) {
    char *title = nullptr;
    size_t title_len = 0;
    long width = 0, height = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "sll", &title, &title_len, &width, &height) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_window(title, width, height);
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_button_new) {
    char *label = nullptr;
    size_t label_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "s", &label, &label_len) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_button(label);
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_entry_new) {
    int id = create_entry();
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_textview_new) {
    int id = create_textview();
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_grid_new) {
    long rows = 1, cols = 1;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "|ll", &rows, &cols) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_grid(rows, cols);
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_label_new) {
    char *text = nullptr;
    size_t text_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "|s", &text, &text_len) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_label(text ? text : "");
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_label_set_text) {
    long label_id = 0;
    char* text = nullptr;
    size_t text_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ls", &label_id, &text, &text_len) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = set_label_text((int)label_id, text);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_label_get_text) {
    long label_id = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &label_id) == FAILURE) {
        RETURN_FALSE;
    }

    char* text = get_label_text((int)label_id);
    if (text) {
        RETVAL_STRING(text);
        g_free(text);  // Liberar el texto que fue duplicado con g_strdup
    } else {
        RETURN_EMPTY_STRING();
    }
}

PHP_FUNCTION(php_gtk_combobox_new) {
    int id = create_combobox();
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_checkbox_new) {
    char *label = nullptr;
    size_t label_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "|s", &label, &label_len) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_checkbox(label ? label : "");
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_radiobutton_new) {
    char *label = nullptr;
    size_t label_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "|s", &label, &label_len) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_radiobutton(label ? label : "");
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_spinbutton_new) {
    int id = create_spinbutton();
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_progressbar_new) {
    int id = create_progressbar();
    RETURN_LONG(id);
}

// Operaciones con contenedores
PHP_FUNCTION(php_gtk_container_add) {
    long container_id, widget_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ll", &container_id, &widget_id) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = container_add(container_id, widget_id);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_grid_attach) {
    long grid_id, widget_id, left, top, width, height;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "llllll", &grid_id, &widget_id, &left, &top, &width, &height) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = grid_attach(grid_id, widget_id, left, top, width, height);
    RETURN_BOOL(result);
}

// Manipulación de datos
PHP_FUNCTION(php_gtk_entry_set_text) {
    long entry_id;
    char *text = nullptr;
    size_t text_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ls", &entry_id, &text, &text_len) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = entry_set_text(entry_id, text);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_entry_get_text) {
    long entry_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &entry_id) == FAILURE) {
        RETURN_FALSE;
    }

    char* text = entry_get_text(entry_id);
    if (text) {
        RETVAL_STRING(text);
        g_free(text); // Liberar el texto de GTK
    } else {
        RETURN_EMPTY_STRING();
    }
}

PHP_FUNCTION(php_gtk_textview_set_text) {
    long textview_id;
    char *text = nullptr;
    size_t text_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ls", &textview_id, &text, &text_len) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = textview_set_text(textview_id, text);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_textview_get_text) {
    long textview_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &textview_id) == FAILURE) {
        RETURN_FALSE;
    }

    char* text = textview_get_text(textview_id);
    if (text) {
        RETVAL_STRING(text);
        g_free(text); // Liberar el texto de GTK
    } else {
        RETURN_EMPTY_STRING();
    }
}

// Funciones para combobox
PHP_FUNCTION(php_gtk_combobox_add_item) {
    long combo_id;
    char *item = nullptr;
    size_t item_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ls", &combo_id, &item, &item_len) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = combobox_add_item(combo_id, item);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_combobox_set_active) {
    long combo_id, index;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ll", &combo_id, &index) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = combobox_set_active(combo_id, index);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_combobox_get_active) {
    long combo_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &combo_id) == FAILURE) {
        RETURN_FALSE;
    }

    int result = combobox_get_active(combo_id);
    RETURN_LONG(result);
}

PHP_FUNCTION(php_gtk_combobox_get_active_text) {
    long combo_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &combo_id) == FAILURE) {
        RETURN_FALSE;
    }

    char* text = combobox_get_active_text(combo_id);
    if (text) {
        RETVAL_STRING(text);
        g_free(text); // Liberar el texto de GTK
    } else {
        RETURN_EMPTY_STRING();
    }
}

// Funciones para image
PHP_FUNCTION(php_gtk_image_new_from_file) {
    char *filename = nullptr;
    size_t filename_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "s", &filename, &filename_len) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_image_from_file(filename);
    if (id != -1) {
        RETURN_LONG(id);
    } else {
        RETURN_FALSE;
    }
}

PHP_FUNCTION(php_gtk_image_new_from_resource) {
    char *resource_name = nullptr;
    size_t resource_name_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "s", &resource_name, &resource_name_len) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_image_from_resource(resource_name);
    if (id != -1) {
        RETURN_LONG(id);
    } else {
        RETURN_FALSE;
    }
}

// Funciones para checkbox
PHP_FUNCTION(php_gtk_checkbox_set_active) {
    long check_id;
    bool active;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "lb", &check_id, &active) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = checkbox_set_active(check_id, active);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_checkbox_get_active) {
    long check_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &check_id) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = checkbox_get_active(check_id);
    RETURN_BOOL(result);
}

// Funciones para radiobutton
PHP_FUNCTION(php_gtk_radiobutton_set_active) {
    long radio_id;
    bool active;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "lb", &radio_id, &active) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = radiobutton_set_active(radio_id, active);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_radiobutton_get_active) {
    long radio_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &radio_id) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = radiobutton_get_active(radio_id);
    RETURN_BOOL(result);
}

// Funciones para spinbutton
PHP_FUNCTION(php_gtk_spinbutton_set_value) {
    long spin_id;
    double value;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ld", &spin_id, &value) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = spinbutton_set_value(spin_id, value);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_spinbutton_get_value) {
    long spin_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &spin_id) == FAILURE) {
        RETURN_FALSE;
    }

    double result = spinbutton_get_value(spin_id);
    RETURN_DOUBLE(result);
}

// Funciones para progressbar
PHP_FUNCTION(php_gtk_progressbar_set_fraction) {
    long progress_id;
    double fraction;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ld", &progress_id, &fraction) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = progressbar_set_fraction(progress_id, fraction);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_progressbar_get_fraction) {
    long progress_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &progress_id) == FAILURE) {
        RETURN_FALSE;
    }

    double result = progressbar_get_fraction(progress_id);
    RETURN_DOUBLE(result);
}

// Visualización
PHP_FUNCTION(php_gtk_widget_show) {
    long widget_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &widget_id) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = widget_show(widget_id);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_message_dialog) {
    long parent_id;
    char *message = nullptr;
    size_t message_len = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ls", &parent_id, &message, &message_len) == FAILURE) {
        RETURN_FALSE;
    }

    WidgetNode* parent = g_registry->getWidget(parent_id);
    if (!parent || !parent->widget) {
        RETURN_FALSE;
    }

    show_message_dialog(parent->widget, message);
    RETURN_TRUE;
}

PHP_FUNCTION(php_gtk_start_main_loop) {
    start_main_loop();
    RETURN_TRUE;
}

// Nueva función para conexión de eventos
PHP_FUNCTION(php_gtk_signal_connect) {
    long widget_id;
    char *signal_name = nullptr;
    size_t signal_name_len = 0;
    zval *callback = nullptr;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "lsz", &widget_id, &signal_name, &signal_name_len, &callback) == FAILURE) {
        RETURN_FALSE;
    }

    // Verificar que el parámetro callback sea callable
    if (!zend_is_callable(callback, 0, NULL)) {
        php_error_docref(NULL, E_WARNING, "Parameter callback is not callable");
        RETURN_FALSE;
    }

    bool result = php_gtk_signal_connect(widget_id, signal_name, callback);
    RETURN_BOOL(result);
}

// Funciones para GtkBox
PHP_FUNCTION(php_gtk_box_new) {
    long orientation = GTK_ORIENTATION_VERTICAL;
    long spacing = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "|ll", &orientation, &spacing) == FAILURE) {
        RETURN_FALSE;
    }

    int id = create_box((int)orientation, (int)spacing);
    RETURN_LONG(id);
}

PHP_FUNCTION(php_gtk_box_pack_start) {
    long box_id, widget_id;
    bool expand = true;
    bool fill = true;
    long padding = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ll|bbl", &box_id, &widget_id, &expand, &fill, &padding) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = box_pack_start((int)box_id, (int)widget_id, expand, fill, (int)padding);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_box_pack_end) {
    long box_id, widget_id;
    bool expand = true;
    bool fill = true;
    long padding = 0;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ll|bbl", &box_id, &widget_id, &expand, &fill, &padding) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = box_pack_end((int)box_id, (int)widget_id, expand, fill, (int)padding);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_box_set_spacing) {
    long box_id, spacing;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "ll", &box_id, &spacing) == FAILURE) {
        RETURN_FALSE;
    }

    bool result = box_set_spacing((int)box_id, (int)spacing);
    RETURN_BOOL(result);
}

PHP_FUNCTION(php_gtk_box_get_spacing) {
    long box_id;

    if (zend_parse_parameters(ZEND_NUM_ARGS(), "l", &box_id) == FAILURE) {
        RETURN_FALSE;
    }

    int spacing = box_get_spacing((int)box_id);
    RETURN_LONG(spacing);
}

// Definición de funciones
const zend_function_entry php_gtk_functions[] = {
    PHP_FE(php_gtk_init, NULL)
    PHP_FE(php_gtk_window_new, NULL)
    PHP_FE(php_gtk_button_new, NULL)
    PHP_FE(php_gtk_entry_new, NULL)
    PHP_FE(php_gtk_textview_new, NULL)
    PHP_FE(php_gtk_grid_new, NULL)
    PHP_FE(php_gtk_combobox_new, NULL)
    PHP_FE(php_gtk_checkbox_new, NULL)
    PHP_FE(php_gtk_radiobutton_new, NULL)
    PHP_FE(php_gtk_spinbutton_new, NULL)
    PHP_FE(php_gtk_progressbar_new, NULL)
    PHP_FE(php_gtk_label_new, NULL)
    PHP_FE(php_gtk_container_add, NULL)
    PHP_FE(php_gtk_grid_attach, NULL)
    PHP_FE(php_gtk_entry_set_text, NULL)
    PHP_FE(php_gtk_entry_get_text, NULL)
    PHP_FE(php_gtk_textview_set_text, NULL)
    PHP_FE(php_gtk_textview_get_text, NULL)
    PHP_FE(php_gtk_combobox_add_item, NULL)
    PHP_FE(php_gtk_combobox_set_active, NULL)
    PHP_FE(php_gtk_combobox_get_active, NULL)
    PHP_FE(php_gtk_combobox_get_active_text, NULL)
    PHP_FE(php_gtk_checkbox_set_active, NULL)
    PHP_FE(php_gtk_checkbox_get_active, NULL)
    PHP_FE(php_gtk_radiobutton_set_active, NULL)
    PHP_FE(php_gtk_radiobutton_get_active, NULL)
    PHP_FE(php_gtk_spinbutton_set_value, NULL)
    PHP_FE(php_gtk_spinbutton_get_value, NULL)
    PHP_FE(php_gtk_progressbar_set_fraction, NULL)
    PHP_FE(php_gtk_label_set_text, NULL)
    PHP_FE(php_gtk_label_get_text, NULL)
    PHP_FE(php_gtk_progressbar_get_fraction, NULL)
    PHP_FE(php_gtk_image_new_from_file, NULL)
    PHP_FE(php_gtk_image_new_from_resource, NULL)
    PHP_FE(php_gtk_box_new, NULL)
    PHP_FE(php_gtk_box_pack_start, NULL)
    PHP_FE(php_gtk_box_pack_end, NULL)
    PHP_FE(php_gtk_box_set_spacing, NULL)
    PHP_FE(php_gtk_box_get_spacing, NULL)
    PHP_FE(php_gtk_widget_show, NULL)
    PHP_FE(php_gtk_message_dialog, NULL)
    PHP_FE(php_gtk_start_main_loop, NULL)
    PHP_FE(php_gtk_signal_connect, NULL)
    PHP_FE_END
};

// Entrada del módulo
zend_module_entry php_gtk_v2_module_entry = {
    STANDARD_MODULE_HEADER,
    "php_gtk_v2",
    php_gtk_functions,
    NULL, // module startup
    NULL, // module shutdown
    NULL, // request startup
    NULL, // request shutdown
    NULL, // info
    "2.0.0",
    STANDARD_MODULE_PROPERTIES
};

// Macro para el módulo
extern "C" {
    ZEND_GET_MODULE(php_gtk_v2)
}