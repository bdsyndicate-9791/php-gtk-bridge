# Análisis de Widgets GTK3 vs PHP-GTK Bridge

## Resumen
Documento que compara los widgets disponibles en GTK3 con los que están implementados en la extensión PHP-GTK Bridge actual.

## Widgets Implementados Actualmente

### Básicos
- [x] GtkWidget (base)
- [x] GtkWindow - `php_gtk_window_new()`
- [x] GtkButton - `php_gtk_button_new()`
- [x] GtkLabel - `php_gtk_label_new()`, `php_gtk_label_set_text()`, `php_gtk_label_get_text()`
- [x] GtkEntry - `php_gtk_entry_new()`, `php_gtk_entry_set_text()`, `php_gtk_entry_get_text()`
- [x] GtkTextView - `php_gtk_textview_new()`, `php_gtk_textview_set_text()`, `php_gtk_textview_get_text()`
- [x] GtkGrid - `php_gtk_grid_new()`, `php_gtk_grid_attach()`
- [x] GtkContainer - `php_gtk_container_add()`

### Controles de Selección
- [x] GtkComboBox - `php_gtk_combobox_new()`, `php_gtk_combobox_add_item()`, `php_gtk_combobox_set_active()`, `php_gtk_combobox_get_active()`, `php_gtk_combobox_get_active_text()`
- [x] GtkCheckBox - `php_gtk_checkbox_new()`, `php_gtk_checkbox_set_active()`, `php_gtk_checkbox_get_active()`
- [x] GtkRadioButton - `php_gtk_radiobutton_new()`, `php_gtk_radiobutton_get_active()`, `php_gtk_radiobutton_set_active()`, `php_gtk_radiobutton_new_with_group()` (recién implementado)

### Controles Numéricos y Progreso
- [x] GtkSpinButton - `php_gtk_spinbutton_new()`, `php_gtk_spinbutton_get_value()`, `php_gtk_spinbutton_set_value()`
- [x] GtkProgressBar - `php_gtk_progressbar_new()`, `php_gtk_progressbar_get_fraction()`, `php_gtk_progressbar_set_fraction()`

### Otros Widgets
- [x] GtkBox - `php_gtk_box_new()`, `php_gtk_box_pack_start()`, `php_gtk_box_pack_end()`, `php_gtk_box_set_spacing()`, `php_gtk_box_get_spacing()`
- [x] GtkFixed (implícito)

## Ejemplo de uso de GtkBox

```php
<?php
// Inicializar GTK
php_gtk_init();

// Crear ventana
$window = php_gtk_window_new("Ejemplo GtkBox", 400, 300);

// Crear contenedor VBox principal (GTK_ORIENTATION_VERTICAL = 1)
$vbox = php_gtk_box_new(1, 5);  // Vertical con espaciado de 5

// Crear algunos widgets
$label1 = php_gtk_label_new("Etiqueta en VBox superior");
$btn1 = php_gtk_button_new("Botón 1");

// Crear contenedor HBox (GTK_ORIENTATION_HORIZONTAL = 0)
$hbox = php_gtk_box_new(0, 5);  // Horizontal con espaciado de 5

$btn2 = php_gtk_button_new("Botón 2");
$btn3 = php_gtk_button_new("Botón 3");

// Añadir widgets al HBox
php_gtk_box_pack_start($hbox, $btn2, false, false, 0);
php_gtk_box_pack_start($hbox, $btn3, false, false, 0);

// Añadir widgets al VBox
php_gtk_box_pack_start($vbox, $label1, false, false, 0);
php_gtk_box_pack_start($vbox, $btn1, false, false, 0);
php_gtk_box_pack_start($vbox, $hbox, false, false, 0);

// Añadir VBox a la ventana
php_gtk_container_add($window, $vbox);

// Mostrar todo
php_gtk_widget_show($window);

// Iniciar bucle principal
php_gtk_start_main_loop();
?>
```

## Widgets Pendientes por Implementar

### Contenedores
- [ ] GtkScrolledWindow - `gtk_scrolled_window_new()` - Contenedor con barras de scroll
- [ ] GtkNotebook - `gtk_notebook_new()` - Contenedor con pestañas
- [ ] GtkPaned - `gtk_paned_new()` - Contenedor divisor
- [ ] GtkViewport - `gtk_viewport_new()` - Contenedor para widgets desplazables
- [ ] GtkOverlay - `gtk_overlay_new()` - Contenedor superposición
- [ ] GtkExpander - `gtk_expander_new()` - Contenedor colapsible
- [ ] GtkFrame - `gtk_frame_new()` - Marco decorativo

### Visualización
- [x] GtkImage - `php_gtk_image_new_from_file()`, `php_gtk_image_new_from_resource()`

### Botones y Controles
- [ ] GtkToggleButton - `gtk_toggle_button_new()` - Botón con estado
- [ ] GtkMenuButton - `gtk_menu_button_new()` - Botón menú
- [ ] GtkLinkButton - `gtk_link_button_new()` - Botón enlace
- [ ] GtkLockButton - `gtk_lock_button_new()` - Botón de bloqueo

### Selección y Visualización
- [ ] GtkTreeView - `gtk_tree_view_new()` - Visor jerárquico complejo
- [ ] GtkImage - `gtk_image_new()` - Visualización de imágenes
- [ ] GtkFileChooserButton - `gtk_file_chooser_button_new()` - Selector de archivos
- [ ] GtkFontButton - `gtk_font_button_new()` - Selector de fuente
- [ ] GtkColorButton - `gtk_color_button_new()` - Selector de color
- [ ] GtkScale - `gtk_scale_new()` - Control deslizante
- [ ] GtkScrollbar - `gtk_scrollbar_new()` - Barra de desplazamiento

### Listas y Controles de Selección Avanzados
- [ ] GtkListBox - `gtk_list_box_new()` - Lista de widgets
- [ ] GtkComboBoxText - `gtk_combo_box_text_new()` - Variante de combo
- [ ] GtkSearchEntry - `gtk_search_entry_new()` - Entrada de búsqueda
- [ ] GtkSpinner - `gtk_spinner_new()` - Animación de carga (diferente de SpinButton)

### Componentes de Diálogo
- [ ] GtkDialog - `gtk_dialog_new()` - Base para diálogos
- [ ] GtkMessageDialog - `gtk_message_dialog_new()` - Diálogo de mensajes
- [ ] GtkFileChooserDialog - `gtk_file_chooser_dialog_new()` - Diálogo de archivos
- [ ] GtkColorChooserDialog - `gtk_color_chooser_dialog_new()` - Diálogo de color
- [ ] GtkFontChooserDialog - `gtk_font_chooser_dialog_new()` - Diálogo de fuente
- [ ] GtkAboutDialog - `gtk_about_dialog_new()` - Diálogo de información

### Widgets de Navegación
- [ ] GtkToolbar - `gtk_toolbar_new()` - Barra de herramientas
- [ ] GtkMenuBar - `gtk_menu_bar_new()` - Barra de menú
- [ ] GtkMenu - `gtk_menu_new()` - Menú contextual
- [ ] GtkMenuItem - `gtk_menu_item_new()` - Elemento de menú
- [ ] GtkSeparatorMenuItem - `gtk_separator_menu_item_new()` - Separador
- [ ] GtkCheckMenuItem - `gtk_check_menu_item_new()` - Menú con casilla
- [ ] GtkRadioMenuItem - `gtk_radio_menu_item_new()` - Menú con radio
- [ ] GtkSeparatorToolItem - `gtk_separator_tool_item_new()` - Separador en toolbar

### Widgets de Layout Avanzados
- [ ] GtkHeaderBar - `gtk_header_bar_new()` - Barra de encabezado
- [ ] GtkActionBar - `gtk_action_bar_new()` - Barra de acciones
- [ ] GtkInfoBar - `gtk_info_bar_new()` - Barra informativa
- [ ] GtkRevealer - `gtk_revealer_new()` - Contenedor revelador
- [ ] GtkPopover - `gtk_popover_new()` - Ventana emergente
- [ ] GtkStack - `gtk_stack_new()` - Contenedor apilado
- [ ] GtkStackSwitcher - `gtk_stack_switcher_new()` - Selector de stack

## Widgets Obsoletos o Reemplazados (No implementar)
- [ ] GtkAlignment (reemplazado por GtkCenterBox, GtkBox, etc.)
- [ ] GtkTable (reemplazado por GtkGrid)
- [ ] GtkFixed (no recomendado para producción)
- [ ] GtkHBox/VBox (reemplazado por GtkBox con orientación)

## Prioridad de Implementación

### Alta Prioridad
- GtkScrolledWindow - Contenedor con scroll (importante para contenido extenso)
- GtkImage - Visualización de imágenes (fundamental para interfaces)
- GtkBox - Contenedor básico horizontal/vertical (importante para layouts)
- GtkDialog - Diálogos base (importante para interacciones)
- GtkHeaderBar - Componente moderno de título

### Media Prioridad  
- GtkScale, GtkScrollbar - Controles numéricos y desplazamiento
- GtkFileChooserDialog - Diálogo de archivos (importante para funcionalidad)
- GtkSpinner - Indicador de actividad
- GtkTreeView - Visualización jerárquica compleja
- GtkMenu - Sistema de menú

### Baja Prioridad
- GtkNotebook - Pestañas
- GtkPaned - División de vistas
- GtkToolbar - Barra de herramientas
- Widgets especializados como GtkInfoBar, GtkRevealer, GtkPopover, etc.

## Notas
- Muchos widgets heredan de GtkBin o GtkContainer y pueden requerir implementación similar
- Para widgets complejos como TreeView se necesitará implementar múltiples componentes relacionados
- Algunos widgets requieren estructuras de datos adicionales (como TreeView con modelos)
- Las señales deben estar correctamente implementadas para cada nuevo widget
- Muchos widgets comparten señales comunes como "show", "hide", "destroy", etc.