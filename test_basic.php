<?php
// Prueba básica para verificar que la extensión funcione correctamente
echo "Iniciando prueba básica...\n";

if (!extension_loaded('php_gtk_v2')) {
    echo "ERROR: Extensión no cargada\n";
    exit(1);
} else {
    echo "✓ Extensión PHP-GTK cargada correctamente\n";
}

// Crear ventana principal
if (!php_gtk_init()) {
    echo "ERROR: No se pudo inicializar PHP-GTK\n";
    exit(1);
} else {
    echo "✓ PHP-GTK inicializado correctamente\n";
}

$window = php_gtk_window_new("Prueba Básica", 400, 300);
echo "✓ Ventana creada con ID: $window\n";

// Crear botones
$btn1 = php_gtk_button_new("Botón 1");
$btn2 = php_gtk_button_new("Botón 2");
$checkbox = php_gtk_checkbox_new("Casilla");

// Crear contenedor
$grid = php_gtk_grid_new(3, 1);
php_gtk_container_add($window, $grid);
php_gtk_grid_attach($grid, $btn1, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $btn2, 0, 1, 1, 1);
php_gtk_grid_attach($grid, $checkbox, 0, 2, 1, 1);

// Funciones de callback nombradas (no anónimas)
function btn1_click_handler($widget_id) {
    echo "✓ Botón 1 clickeado (ID: $widget_id)\n";
}

function btn2_click_handler($widget_id) {
    echo "✓ Botón 2 clickeado (ID: $widget_id)\n";
}

function checkbox_toggled_handler($widget_id) {
    $state = php_gtk_checkbox_get_active($widget_id) ? "ACTIVADA" : "DESACTIVADA";
    echo "✓ Checkbox $state (ID: $widget_id)\n";
}

// Conectar señales
if (php_gtk_signal_connect($btn1, "clicked", 'btn1_click_handler')) {
    echo "✓ Conectado evento clicked para Botón 1 (ID: $btn1)\n";
} else {
    echo "✗ ERROR: No se pudo conectar evento para Botón 1\n";
}

if (php_gtk_signal_connect($btn2, "clicked", 'btn2_click_handler')) {
    echo "✓ Conectado evento clicked para Botón 2 (ID: $btn2)\n";
} else {
    echo "✗ ERROR: No se pudo conectar evento para Botón 2\n";
}

if (php_gtk_signal_connect($checkbox, "toggled", 'checkbox_toggled_handler')) {
    echo "✓ Conectado evento toggled para Checkbox (ID: $checkbox)\n";
} else {
    echo "✗ ERROR: No se pudo conectar evento para Checkbox\n";
}

// Mostrar widgets
php_gtk_widget_show($window);

echo "✓ Interfaz creada y mostrada. Iniciando bucle principal...\n";
echo "✓ Los eventos deben funcionar sin problemas.\n";
echo "✓ Haz clic en los botones o cambia la casilla para verificar los eventos.\n";

// Iniciar bucle principal
php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>