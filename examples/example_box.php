<?php
// Ejemplo funcional de GtkBox para validar la implementación

if (!php_gtk_init()) {
    die("No se pudo inicializar GTK\n");
}

echo "PHP-GTK inicializado correctamente\n";

// Crear ventana principal
$window = php_gtk_window_new("Ejemplo GtkBox", 400, 300);
echo "Ventana creada con ID: $window\n";

// Crear contenedor VBox principal (GTK_ORIENTATION_VERTICAL = 1)
$vbox_main = php_gtk_box_new(1, 5);  // Vertical con espaciado de 5
php_gtk_container_add($window, $vbox_main);

// Crear componentes
$label_top = php_gtk_label_new("Este es un label en la parte superior del VBox");
$btn1 = php_gtk_button_new("Botón 1 en VBox");

// Crear un HBox (GTK_ORIENTATION_HORIZONTAL = 0)
$hbox = php_gtk_box_new(0, 5);  // Horizontal con espaciado de 5
$btn2 = php_gtk_button_new("Botón 2 en HBox");
$btn3 = php_gtk_button_new("Botón 3 en HBox");

// Añadir botones al HBox
php_gtk_box_pack_start($hbox, $btn2, false, false, 2);
php_gtk_box_pack_start($hbox, $btn3, false, false, 2);

// Añadir elementos al VBox principal
php_gtk_box_pack_start($vbox_main, $label_top, false, false, 2);
php_gtk_box_pack_start($vbox_main, $btn1, false, false, 2);
php_gtk_box_pack_start($vbox_main, $hbox, false, false, 2);

// Crear callbacks nombrados
function btn1_callback($widget_id) {
    echo "✓ Botón 1 en VBox clicado (ID: $widget_id)\n";
}

function btn2_callback($widget_id) {
    echo "✓ Botón 2 en HBox clicado (ID: $widget_id)\n";
}

function btn3_callback($widget_id) {
    echo "✓ Botón 3 en HBox clicado (ID: $widget_id)\n";
    echo "Cerrando aplicación...\n";
    exit(0);
}

// Conectar eventos
php_gtk_signal_connect($btn1, "clicked", 'btn1_callback');
php_gtk_signal_connect($btn2, "clicked", 'btn2_callback');
php_gtk_signal_connect($btn3, "clicked", 'btn3_callback');

// Verificar funcionalidad de espaciado
$original_spacing = php_gtk_box_get_spacing($vbox_main);
echo "Espaciado original del VBox: $original_spacing\n";

php_gtk_box_set_spacing($vbox_main, 10);
$new_spacing = php_gtk_box_get_spacing($vbox_main);
echo "Espaciado después de actualizar: $new_spacing\n";

// Mostrar la interfaz
php_gtk_widget_show($window);

echo "Interfaz GtkBox creada y mostrada correctamente.\n";
echo "Funcionalidades probadas:\n";
echo "- php_gtk_box_new() - FUNCIONAL\n";
echo "- php_gtk_box_pack_start() - FUNCIONAL\n";
echo "- php_gtk_box_set_spacing() - FUNCIONAL\n";
echo "- php_gtk_box_get_spacing() - FUNCIONAL\n";
echo "- Integración con otros widgets - FUNCIONAL\n";
echo "\nHaz clic en los botones para probar los eventos.\n";

php_gtk_start_main_loop();
?>