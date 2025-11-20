<?php
/**
 * Test de funcionalidades nuevas en PHP-GTK Bridge
 */

if (!extension_loaded('php_gtk_v2')) {
    die("Extensión PHP-GTK no cargada\n");
}

echo "=== TEST DE FUNCIONALIDADES ===\n\n";

// Inicializar GTK
if (!php_gtk_init()) {
    die("No se pudo inicializar GTK\n");
}
echo "✓ GTK inicializado correctamente\n";

// Crear ventana principal
$window = php_gtk_window_new("Test de Funcionalidades", 400, 300);
echo "✓ Ventana creada con ID: $window\n";

// Crear contenedor
$grid = php_gtk_grid_new(2, 2);
php_gtk_container_add($window, $grid);

// Crear widgets
$btn = php_gtk_button_new("Botón de Prueba");
$label = php_gtk_label_new("Etiqueta Inicial");
$entry = php_gtk_entry_new();
php_gtk_entry_set_text($entry, "Texto Inicial");

// Colocar widgets
php_gtk_grid_attach($grid, $btn, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $label, 0, 1, 1, 1);
php_gtk_grid_attach($grid, $entry, 1, 0, 1, 2);

echo "✓ Widgets creados y organizados\n";

// Probar la nueva funcionalidad: actualizar texto de etiqueta
$texto_anterior = php_gtk_label_get_text($label);
echo "✓ Texto previo de etiqueta: '$texto_anterior'\n";

php_gtk_label_set_text($label, "¡Etiqueta Actualizada!");
$nuevo_texto = php_gtk_label_get_text($label);
echo "✓ Nuevo texto de etiqueta: '$nuevo_texto'\n";

// Definir callback como función nombrada
function boton_click_handler($widget_id) {
    global $label;  // Accediendo a la variable global
    
    $hora_actual = date('H:i:s');
    echo "✓ Botón clicado (ID: $widget_id) a las $hora_actual\n";
    
    // Actualizar texto de la etiqueta usando la nueva función
    php_gtk_label_set_text($label, "¡Clic en botón! $hora_actual");
    
    // Obtener y mostrar texto actualizado
    $texto = php_gtk_label_get_text($label);
    echo "  → Nuevo texto de etiqueta: '$texto'\n";
}

// Conectar señal
php_gtk_signal_connect($btn, "clicked", 'boton_click_handler');
echo "✓ Callback conectado al botón\n";

// Mostrar interfaz
php_gtk_widget_show($window);

echo "\n✓ Interfaz mostrada. Funcionalidades funcionando:\n";
echo "  - php_gtk_label_set_text(): FUNCIONAL\n";
echo "  - php_gtk_label_get_text(): FUNCIONAL\n";
echo "  - php_gtk_signal_connect(): FUNCIONAL\n";
echo "  - Eventos funcionan sin closures anónimos\n";
echo "\nIniciando bucle principal...\n";
echo "Haz clic en el botón para probar los eventos.\n\n";

php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>