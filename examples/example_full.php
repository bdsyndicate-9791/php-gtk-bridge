<?php
// Ejemplo de uso de la extensión PHP-GTK mejorada
// Este ejemplo muestra todas las funcionalidades de la extensión

// Inicializar GTK
if (!php_gtk_init()) {
    die("Error al inicializar PHP-GTK\n");
}

echo "PHP-GTK inicializado correctamente\n";

// Crear una ventana principal
$window = php_gtk_window_new("Ejemplo PHP-GTK Completo", 600, 400);
echo "Ventana creada con ID: $window\n";

// Crear un contenedor principal (rejilla para organizar elementos)
$main_grid = php_gtk_grid_new(10, 2); // 10 filas, 2 columnas
php_gtk_container_add($window, $main_grid);

// Crear y agregar botones
$button1 = php_gtk_button_new("Botón 1");
$button2 = php_gtk_button_new("Botón 2");

// Crear campo de entrada
$entry = php_gtk_entry_new();
php_gtk_entry_set_text($entry, "Texto de ejemplo");

// Crear área de texto (TextView)
$textview = php_gtk_textview_new();
php_gtk_textview_set_text($textview, "Área de texto\ncon múltiples líneas");

// Crear etiquetas
$label1 = php_gtk_label_new("Campo de entrada:");
$label2 = php_gtk_label_new("Área de texto:");

// Crear combo box
$combobox = php_gtk_combobox_new();
php_gtk_combobox_add_item($combobox, "Opción 1");
php_gtk_combobox_add_item($combobox, "Opción 2");
php_gtk_combobox_add_item($combobox, "Opción 3");

// Crear checkboxes
$checkbox1 = php_gtk_checkbox_new("Casilla 1");
$checkbox2 = php_gtk_checkbox_new("Casilla 2");

// Crear radio buttons
$radiobutton1 = php_gtk_radiobutton_new("Opción A");
$radiobutton2 = php_gtk_radiobutton_new("Opción B");

// Crear spin button
$spinbutton = php_gtk_spinbutton_new();
php_gtk_spinbutton_set_value($spinbutton, 50);

// Crear progress bar
$progressbar = php_gtk_progressbar_new();
php_gtk_progressbar_set_fraction($progressbar, 0.5); // 50%

// Organizar los elementos en la rejilla
php_gtk_grid_attach($main_grid, $label1, 0, 0, 1, 1); // fila 0, col 0
php_gtk_grid_attach($main_grid, $entry, 1, 0, 1, 1); // fila 0, col 1
php_gtk_grid_attach($main_grid, $label2, 0, 1, 1, 1); // fila 1, col 0
php_gtk_grid_attach($main_grid, $textview, 1, 1, 1, 2); // fila 1-2, col 1
php_gtk_grid_attach($main_grid, $combobox, 0, 3, 2, 1); // fila 3, cols 0-1
php_gtk_grid_attach($main_grid, $checkbox1, 0, 4, 1, 1); // fila 4, col 0
php_gtk_grid_attach($main_grid, $checkbox2, 1, 4, 1, 1); // fila 4, col 1
php_gtk_grid_attach($main_grid, $radiobutton1, 0, 5, 1, 1); // fila 5, col 0
php_gtk_grid_attach($main_grid, $radiobutton2, 1, 5, 1, 1); // fila 5, col 1
php_gtk_grid_attach($main_grid, $spinbutton, 0, 6, 2, 1); // fila 6, cols 0-1
php_gtk_grid_attach($main_grid, $progressbar, 0, 7, 2, 1); // fila 7, cols 0-1
php_gtk_grid_attach($main_grid, $button1, 0, 8, 1, 1); // fila 8, col 0
php_gtk_grid_attach($main_grid, $button2, 1, 8, 1, 1); // fila 8, col 1

// Conectar eventos
php_gtk_signal_connect($button1, "clicked", function($widget_id) {
    echo "Botón 1 clicado (ID: $widget_id)\n";
    php_gtk_message_dialog($widget_id, "Botón 1 fue clicado!");
});

php_gtk_signal_connect($button2, "clicked", function($widget_id) {
    echo "Botón 2 clicado (ID: $widget_id)\n";
});

php_gtk_signal_connect($checkbox1, "toggled", function($widget_id) {
    $state = php_gtk_checkbox_get_active($widget_id) ? "activada" : "desactivada";
    echo "Casilla 1 ahora está $state (ID: $widget_id)\n";
});

// Mostrar la ventana y todos sus hijos
php_gtk_widget_show($window);

echo "Interfaz creada y mostrada. Iniciando bucle principal...\n";

// Iniciar el bucle principal de GTK
php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>