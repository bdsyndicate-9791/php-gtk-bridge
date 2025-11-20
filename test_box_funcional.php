<?php
// Ejemplo de uso de GtkBox en PHP-GTK Bridge (versión funcional)

if (!php_gtk_init()) {
    die("No se pudo inicializar PHP-GTK\n");
}

echo "PHP-GTK inicializado correctamente\n";

// Crear ventana principal
$window = php_gtk_window_new("Ejemplo GtkBox", 400, 300);
echo "Ventana creada con ID: $window\n";

// Crear un vbox principal (orientación vertical) - valor 1 para vertical
$vbox = php_gtk_box_new(1 /* GTK_ORIENTATION_VERTICAL */, 5);  // Espaciado 5
php_gtk_container_add($window, $vbox);

// Crear botones
$btn1 = php_gtk_button_new("Botón Superior");
$btn2 = php_gtk_button_new("Botón Medio");
$btn3 = php_gtk_button_new("Cerrar");

// Empaquetar botones en el vbox
php_gtk_box_pack_start($vbox, $btn1, false, true, 2);
php_gtk_box_pack_start($vbox, $btn2, false, true, 2);
php_gtk_box_pack_start($vbox, $btn3, false, true, 2);

// Crear un hbox secundario
$hbox = php_gtk_box_new(0 /* GTK_ORIENTATION_HORIZONTAL */, 3);  // Espaciado 3

// Crear etiquetas para el hbox
$label1 = php_gtk_label_new("Izquierda");
$label2 = php_gtk_label_new("Derecha");

// Empaquetar etiquetas en el hbox
php_gtk_box_pack_start($hbox, $label1, true, true, 1);
php_gtk_box_pack_start($hbox, $label2, true, true, 1);

// Añadir el hbox al vbox principal
php_gtk_box_pack_start($vbox, $hbox, false, false, 2);

// Establecer espaciado en el vbox
php_gtk_box_set_spacing($vbox, 10);

// Obtener y mostrar espaciado actual
$spacing = php_gtk_box_get_spacing($vbox);
echo "Espaciado del VBox: $spacing\n";

// Crear callbacks como funciones nombradas
function btn1_clicked($widget_id) {
    echo "Botón Superior clicado (ID: $widget_id)\n";
    global $label1;
    php_gtk_label_set_text($label1, "Botón 1: " . date('H:i:s'));
}

function btn2_clicked($widget_id) {
    echo "Botón Medio clicado (ID: $widget_id)\n";
    global $label2;
    php_gtk_label_set_text($label2, "Botón 2: " . date('H:i:s'));
}

function btn3_clicked($widget_id) {
    echo "Botón Cerrar clicado (ID: $widget_id)\n";
    echo "Cerrando aplicación...\n";
    exit(0);
}

// Conectar eventos a los botones
php_gtk_signal_connect($btn1, "clicked", 'btn1_clicked');
php_gtk_signal_connect($btn2, "clicked", 'btn2_clicked');
php_gtk_signal_connect($btn3, "clicked", 'btn3_clicked');

// Mostrar la interfaz
php_gtk_widget_show($window);

echo "Interfaz con VBox y HBox creada y mostrada\n";
echo "Iniciando bucle principal...\n";
echo "Haz clic en los botones para probar los eventos.\n";

php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>