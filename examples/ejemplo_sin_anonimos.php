<?php
// Ejemplo simple sin usar closures/anónimos
// Usando funciones nombradas en lugar de callbacks anónimos

// Inicializar GTK
php_gtk_init();

// Crear una ventana principal
$window = php_gtk_window_new("Ejemplo sin Anónimos", 400, 300);

// Crear un contenedor principal
$main_grid = php_gtk_grid_new(3, 2);
php_gtk_container_add($window, $main_grid);

// Crear botones
$btn1 = php_gtk_button_new("Botón 1");
$btn2 = php_gtk_button_new("Botón 2");
$btn3 = php_gtk_button_new("Cerrar");

// Colocar los botones en la rejilla
php_gtk_grid_attach($main_grid, $btn1, 0, 0, 1, 1); // fila 0, col 0
php_gtk_grid_attach($main_grid, $btn2, 1, 0, 1, 1); // fila 0, col 1
php_gtk_grid_attach($main_grid, $btn3, 0, 1, 2, 1); // fila 1, cols 0-1

// Definir funciones nombradas para los callbacks
function boton1_click($widget_id) {
    echo "✓ Botón 1 clicado (ID: $widget_id)\n";
    echo "  -> ¡Función nombrada funcionando correctamente!\n";
}

function boton2_click($widget_id) {
    echo "✓ Botón 2 clicado (ID: $widget_id)\n";
    echo "  -> ¡Función nombrada funcionando correctamente!\n";
}

function boton_cerrar_click($widget_id) {
    echo "✓ Botón Cerrar clicado (ID: $widget_id)\n";
    echo "  -> Cerrando aplicación...\n";
    exit(0);
}

// Conectar eventos de click a los botones usando funciones nombradas
php_gtk_signal_connect($btn1, "clicked", 'boton1_click');
php_gtk_signal_connect($btn2, "clicked", 'boton2_click');
php_gtk_signal_connect($btn3, "clicked", 'boton_cerrar_click');

// Mostrar la ventana y todos sus hijos
php_gtk_widget_show($window);

echo "Interfaz creada y mostrada. Iniciando bucle principal...\n";
echo "Ahora puedes hacer clic en los botones para probar los eventos.\n";
echo "Click en el botón 'Cerrar' para salir.\n\n";

// Iniciar el bucle principal de GTK
php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>