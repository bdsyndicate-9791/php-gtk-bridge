<?php
// Ejemplo de formulario sin closures ni anónimos
// Demostrando el uso adecuado de callbacks nombrados

php_gtk_init();

$ventana = php_gtk_window_new("Formulario sin Closures", 400, 300);

// Contenedor principal
$contenedor = php_gtk_grid_new(5, 3);
php_gtk_container_add($ventana, $contenedor);

// Crear elementos del formulario
$titulo_form = php_gtk_label_new("Formulario de Ejemplo");
$etiq_nombre = php_gtk_label_new("Nombre:");
$campo_nombre = php_gtk_entry_new();
$etiq_correo = php_gtk_label_new("Correo:");
$campo_correo = php_gtk_entry_new();
$boton_guardar = php_gtk_button_new("Guardar");
$boton_limpiar = php_gtk_button_new("Limpiar");
$boton_salir = php_gtk_button_new("Salir");

// Organizar elementos
php_gtk_grid_attach($contenedor, $titulo_form, 0, 0, 2, 1);
php_gtk_grid_attach($contenedor, $etiq_nombre, 0, 1, 1, 1);
php_gtk_grid_attach($contenedor, $campo_nombre, 1, 1, 1, 1);
php_gtk_grid_attach($contenedor, $etiq_correo, 0, 2, 1, 1);
php_gtk_grid_attach($contenedor, $campo_correo, 1, 2, 1, 1);
php_gtk_grid_attach($contenedor, $boton_guardar, 0, 3, 1, 1);
php_gtk_grid_attach($contenedor, $boton_limpiar, 1, 3, 1, 1);
php_gtk_grid_attach($contenedor, $boton_salir, 0, 4, 2, 1);

// Definir funciones nombradas para manejar eventos
function formulario_guardar($widget_id) {
    global $campo_nombre, $campo_correo;
    
    $nombre = php_gtk_entry_get_text($campo_nombre);
    $correo = php_gtk_entry_get_text($campo_correo);
    
    echo "Guardando formulario...\n";
    echo "Nombre: $nombre\n";
    echo "Correo: $correo\n";
    echo "¡Formulario guardado exitosamente!\n\n";
}

function formulario_limpiar($widget_id) {
    global $campo_nombre, $campo_correo;
    
    php_gtk_entry_set_text($campo_nombre, "");
    php_gtk_entry_set_text($campo_correo, "");
    
    echo "Formulario limpiado.\n\n";
}

function formulario_salir($widget_id) {
    echo "Saliendo del formulario...\n";
    exit(0);
}

// Conectar señales usando funciones nombradas
php_gtk_signal_connect($boton_guardar, "clicked", 'formulario_guardar');
php_gtk_signal_connect($boton_limpiar, "clicked", 'formulario_limpiar');
php_gtk_signal_connect($boton_salir, "clicked", 'formulario_salir');

// Configurar valores predeterminados
php_gtk_entry_set_text($campo_nombre, "Juan Pérez");
php_gtk_entry_set_text($campo_correo, "juan@example.com");

// Mostrar interfaz
php_gtk_widget_show($ventana);

echo "Formulario sin closures cargado.\n";
echo "Campos disponibles para edición:\n";
echo "- Nombre (predeterminado: Juan Pérez)\n";
echo "- Correo (predeterminado: juan@example.com)\n";
echo "Botones:\n";
echo "- Guardar: guarda los datos del formulario\n";
echo "- Limpiar: limpia los campos\n";
echo "- Salir: cierra la aplicación\n\n";

php_gtk_start_main_loop();

echo "Formulario cerrado.\n";
?>