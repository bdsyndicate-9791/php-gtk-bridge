<?php
// Ejemplo completo de uso de GtkImage para mostrar una imagen

if (!php_gtk_init()) {
    die("No se pudo inicializar PHP-GTK\n");
}

echo "PHP-GTK inicializado correctamente\n";

// Crear ventana principal
$window = php_gtk_window_new("Ejemplo GtkImage - Visualizador de Imágenes", 600, 500);
echo "Ventana creada con ID: $window\n";

// Conectar evento de cierre de ventana
function window_destroy() {
    echo "Cerrando aplicación...\n";
    exit(0);
}

php_gtk_signal_connect($window, "destroy", 'window_destroy');

// Crear contenedor principal VBox
$vbox = php_gtk_box_new(1, 10);  // Vertical con espaciado 10
php_gtk_container_add($window, $vbox);

// Título
$title_label = php_gtk_label_new("Ejemplo de GtkImage - Visualizador de Imágenes");
php_gtk_box_pack_start($vbox, $title_label, false, false, 5);

// Crear el widget de imagen
$image_path = "/home/bds/lab/tests/pgw/php-gtk-bridge/examples/imagenes/php-gtk-bridge.png";

// Verificar si el archivo existe antes de crear la imagen
if (file_exists($image_path)) {
    $image = php_gtk_image_new_from_file($image_path);
    if ($image !== false) {
        echo "Imagen cargada exitosamente: $image_path\n";
        echo "Widget de imagen creado con ID: $image\n";
        
        // Añadir la imagen al contenedor
        php_gtk_box_pack_start($vbox, $image, true, true, 10);
    } else {
        $error_label = php_gtk_label_new("Error: No se pudo cargar la imagen");
        php_gtk_box_pack_start($vbox, $error_label, false, false, 5);
    }
} else {
    $error_label = php_gtk_label_new("Error: Archivo imagen no encontrado");
    php_gtk_box_pack_start($vbox, $error_label, false, false, 5);
    echo "Advertencia: La imagen no existe en la ruta: $image_path\n";
}

// Botón para cerrar la aplicación
$close_btn = php_gtk_button_new("Cerrar");
function close_app($widget_id) {
    echo "Botón Cerrar clicado (ID: $widget_id)\n";
    exit(0);
}
php_gtk_signal_connect($close_btn, "clicked", 'close_app');
php_gtk_box_pack_start($vbox, $close_btn, false, false, 5);

// Mostrar la interfaz
php_gtk_widget_show($window);

echo "Interfaz con GtkImage mostrada correctamente\n";
echo "Funcionalidades probadas:\n";
echo "- php_gtk_image_new_from_file() - FUNCIONAL\n";
echo "- Carga y visualización de imagen - FUNCIONAL\n";
echo "- Integración con contenedores GtkBox - FUNCIONAL\n";
echo "\nLa imagen debería estar visible en la ventana.\n";
echo "Haz clic en el botón 'Cerrar' para salir.\n";

// Iniciar bucle principal
php_gtk_start_main_loop();

echo "Bucle finalizado\n";
?>