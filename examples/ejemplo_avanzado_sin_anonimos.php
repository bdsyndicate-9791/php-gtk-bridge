<?php
// Ejemplo avanzado sin usar closures/anónimos
// Usando funciones nombradas y callbacks convencionales

php_gtk_init();

// Variables globales para almacenar el estado
global $contador_clicks;
$contador_clicks = 0;

$ventana = php_gtk_window_new("Ejemplo Avanzado sin Anónimos", 500, 400);

// Crear contenedores
$contenedor_principal = php_gtk_grid_new(4, 3);
php_gtk_container_add($ventana, $contenedor_principal);

// Crear widgets
$boton_contar = php_gtk_button_new("Contar Clicks");
$boton_reiniciar = php_gtk_button_new("Reiniciar");
$boton_salir = php_gtk_button_new("Salir");
$entrada_texto = php_gtk_entry_new();
$texto_area = php_gtk_textview_new();
$etiqueta_estado = php_gtk_label_new("Estado: Listo");
$checkbox_activo = php_gtk_checkbox_new("Activo");

// Organizar widgets en la grilla
php_gtk_grid_attach($contenedor_principal, $boton_contar, 0, 0, 1, 1);
php_gtk_grid_attach($contenedor_principal, $boton_reiniciar, 1, 0, 1, 1);
php_gtk_grid_attach($contenedor_principal, $boton_salir, 2, 0, 1, 1);
php_gtk_grid_attach($contenedor_principal, $entrada_texto, 0, 1, 3, 1);
php_gtk_grid_attach($contenedor_principal, $texto_area, 0, 2, 3, 1);
php_gtk_grid_attach($contenedor_principal, $etiqueta_estado, 0, 3, 1, 1);
php_gtk_grid_attach($contenedor_principal, $checkbox_activo, 1, 3, 1, 1);

// Definir funciones nombradas para los callbacks
function manejar_click_contar($widget_id) {
    global $contador_clicks;
    $contador_clicks++;
    echo "Botón contado. Total: $contador_clicks\n";
    php_gtk_widget_show($widget_id);  // Solo para mostrar que recibimos el ID
}

function manejar_click_reiniciar($widget_id) {
    global $contador_clicks;
    $contador_clicks = 0;
    echo "Contador reiniciado.\n";
}

function manejar_click_salir($widget_id) {
    echo "Saliendo de la aplicación...\n";
    exit(0);
}

function manejar_texto_cambiado($widget_id) {
    $texto = php_gtk_entry_get_text($widget_id);
    echo "Texto cambiado a: '$texto'\n";
}

function manejar_checkbox_toggled($widget_id) {
    $activo = php_gtk_checkbox_get_active($widget_id);
    echo "Checkbox " . ($activo ? "activo" : "inactivo") . "\n";
}

// Conectar señales usando funciones nombradas
php_gtk_signal_connect($boton_contar, "clicked", 'manejar_click_contar');
php_gtk_signal_connect($boton_reiniciar, "clicked", 'manejar_click_reiniciar');
php_gtk_signal_connect($boton_salir, "clicked", 'manejar_click_salir');
php_gtk_signal_connect($entrada_texto, "changed", 'manejar_texto_cambiado');  // nota: no todos los widgets tienen "changed"
php_gtk_signal_connect($checkbox_activo, "toggled", 'manejar_checkbox_toggled');

// Configurar entrada de texto
php_gtk_entry_set_text($entrada_texto, "Ejemplo sin closures");

// Mostrar interfaz
php_gtk_widget_show($ventana);

echo "Aplicación avanzada sin closures iniciada.\n";
echo "Funcionalidades disponibles:\n";
echo "- Botón contar: incrementa un contador\n";
echo "- Botón reiniciar: reinicia el contador\n";
echo "- Botón salir: termina la aplicación\n";
echo "- Checkbox: cambia estado\n";
echo "Intente hacer clic en los diferentes botones.\n\n";

php_gtk_start_main_loop();
?>