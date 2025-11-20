<?php
// Probar con mensajes únicos para cada botón
php_gtk_init();

$window = php_gtk_window_new("Test", 300, 200);

$btn1 = php_gtk_button_new("Boton 1");
$btn2 = php_gtk_button_new("Boton 2");

$grid = php_gtk_grid_new(2, 1);
php_gtk_container_add($window, $grid);
php_gtk_grid_attach($grid, $btn1, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $btn2, 0, 1, 1, 1);

// Definir callbacks con identificadores únicos
$callback1 = function($id) {
    echo "CALLBACK1 - ID:" . $id . "\n";
};
$callback2 = function($id) {
    echo "CALLBACK2 - ID:" . $id . "\n";
};

php_gtk_signal_connect($btn1, "clicked", $callback1);
php_gtk_signal_connect($btn2, "clicked", $callback2);

php_gtk_widget_show($window);
php_gtk_start_main_loop();
?>