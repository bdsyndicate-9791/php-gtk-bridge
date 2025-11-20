<?php
// Ejemplo de uso de GtkBox en PHP-GTK Bridge

if (!php_gtk_init()) {
    die("No se pudo inicializar PHP-GTK\n");
}

echo "PHP-GTK inicializado correctamente\n";

// Crear ventana principal
$window = php_gtk_window_new("Ejemplo GtkBox", 400, 300);
echo "Ventana creada con ID: $window\n";

// Crear un VBox principal
$vbox = php_gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);  // Orientación vertical, espaciado de 5
php_gtk_container_add($window, $vbox);

// Crear algunos botones
$btn1 = php_gtk_button_new("Botón Superior");
$btn2 = php_gtk_button_new("Botón Central");
$btn3 = php_gtk_button_new("Botón Inferior");

// Añadir botones al VBox
php_gtk_box_pack_start($vbox, $btn1, false, false, 0);  // expand=false, fill=false, padding=0
php_gtk_box_pack_start($vbox, $btn2, true, true, 5);   // expand=true, fill=true, padding=5
php_gtk_box_pack_start($vbox, $btn3, false, false, 0);

// Crear un HBox para contenido adicional
$hbox = php_gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 3);  // Orientación horizontal, espaciado de 3

// Crear etiquetas para el HBox
$label1 = php_gtk_label_new("Etiqueta Izquierda");
$label2 = php_gtk_label_new("Etiqueta Derecha");

// Añadir etiquetas al HBox
php_gtk_box_pack_start($hbox, $label1, true, true, 0);
php_gtk_box_pack_start($hbox, $label2, true, true, 0);

// Añadir el HBox al VBox principal
php_gtk_box_pack_start($vbox, $hbox, false, false, 0);

// Establecer espaciado en el VBox
php_gtk_box_set_spacing($vbox, 10);

// Obtener y mostrar el espaciado actual
$current_spacing = php_gtk_box_get_spacing($vbox);
echo "Espaciado actual del VBox: $current_spacing\n";

// Crear callbacks nombradas para los botones
function button1_clicked($widget_id) {
    echo "Botón Superior clicado (ID: $widget_id)\n";
    global $label1;
    php_gtk_label_set_text($label1, "Botón 1 clicado!");
}

function button2_clicked($widget_id) {
    echo "Botón Central clicado (ID: $widget_id)\n";
    global $label2;
    php_gtk_label_set_text($label2, "Botón 2 clicado!");
}

function button3_clicked($widget_id) {
    echo "Botón Inferior clicado (ID: $widget_id)\n";
    echo "Cerrando aplicación...\n";
    exit(0);
}

// Conectar eventos
php_gtk_signal_connect($btn1, "clicked", 'button1_clicked');
php_gtk_signal_connect($btn2, "clicked", 'button2_clicked');
php_gtk_signal_connect($btn3, "clicked", 'button3_clicked');

// Mostrar la interfaz
php_gtk_widget_show($window);

echo "Interfaz con VBox y HBox creada y mostrada\n";
echo "Botones y etiquetas organizados con GtkBox\n";
echo "Iniciando bucle principal...\n";

php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>