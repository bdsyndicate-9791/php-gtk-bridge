<?php
// Inicializar GTK
if (!php_gtk_init()) {
    die("Error al inicializar PHP-GTK\n");
}

echo "PHP-GTK inicializado correctamente\n";

// Crear una ventana principal
$window = php_gtk_window_new("Test de Botones", 400, 300);
echo "Ventana creada con ID: $window\n";

// Crear un contenedor principal
$main_grid = php_gtk_grid_new(3, 2); // 3 filas, 2 columnas
php_gtk_container_add($window, $main_grid);

// Crear botones
$btn1 = php_gtk_button_new("Botón 1 - Click Me!");
$btn2 = php_gtk_button_new("Botón 2 - Click Me Too!");
$btn3 = php_gtk_button_new("Cerrar");

// Colocar los botones en la rejilla
php_gtk_grid_attach($main_grid, $btn1, 0, 0, 1, 1); // fila 0, col 0
php_gtk_grid_attach($main_grid, $btn2, 1, 0, 1, 1); // fila 0, col 1
php_gtk_grid_attach($main_grid, $btn3, 0, 1, 2, 1); // fila 1, cols 0-1

// Conectar eventos de click a los botones
php_gtk_signal_connect($btn1, "clicked", function($widget_id) {
    echo "✓ Botón 1 clicado (ID: $widget_id)\n";
    echo "  -> ¡Evento de click funcionando correctamente!\n";
});

php_gtk_signal_connect($btn3, "clicked", function($widget_id) {
    echo "✓ Botón Cerrar clicado (ID: $widget_id)\n";
    echo "  -> Cerrando aplicación...\n";
    exit(0);
});


php_gtk_signal_connect($btn2, "clicked", function($widget_id) {
    echo "✓ Botón 2 clicado (ID: $widget_id)\n";
    echo "  -> ¡Evento de click funcionando correctamente!\n";
});


// Mostrar la ventana y todos sus hijos
php_gtk_widget_show($window);

echo "Interfaz creada y mostrada. Iniciando bucle principal...\n";
echo "Ahora puedes hacer clic en los botones para probar los eventos.\n";
echo "Click en el botón 'Cerrar' para salir.\n\n";

// Iniciar el bucle principal de GTK
php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>