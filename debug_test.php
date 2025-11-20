<?php
// Inicializar GTK
php_gtk_init();

// Crear ventana
$window = php_gtk_window_new("Debug Test", 300, 200);

// Crear botones y checkbox
$btn1 = php_gtk_button_new("Botón 1");
$btn2 = php_gtk_button_new("Botón 2");
$chk1 = php_gtk_checkbox_new("Checkbox");

// Crear contenedor y organizar elementos
$grid = php_gtk_grid_new(3, 1);
php_gtk_container_add($window, $grid);
php_gtk_grid_attach($grid, $btn1, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $btn2, 0, 1, 1, 1);
php_gtk_grid_attach($grid, $chk1, 0, 2, 1, 1);

// Conectar eventos
echo "Conectando evento clicked para botón 1 (ID: $btn1)...\n";
php_gtk_signal_connect($btn1, "clicked", function($widget_id) {
    echo "=== BOTÓN 1 EVENTO CLICKED (ID: $widget_id) ===\n";
});

echo "Conectando evento clicked para botón 2 (ID: $btn2)...\n";
php_gtk_signal_connect($btn2, "clicked", function($widget_id) {
    echo "=== BOTÓN 2 EVENTO CLICKED (ID: $widget_id) ===\n";
});

echo "Conectando evento toggled para checkbox (ID: $chk1)...\n";
php_gtk_signal_connect($chk1, "toggled", function($widget_id) {
    echo "=== CHECKBOX EVENTO TOGGLED (ID: $widget_id) ===\n";
});

// Mostrar interfaz
php_gtk_widget_show($window);

echo "Interfaz mostrada. Iniciando bucle...\n";
php_gtk_start_main_loop();
?>