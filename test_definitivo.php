<?php
// Prueba definitiva para distinguir el problema

php_gtk_init();

$window = php_gtk_window_new("Test Definitivo", 400, 300);

$btn1 = php_gtk_button_new("Btn1 Anonimo");
$btn2 = php_gtk_button_new("Btn2 Anonimo");
$btn3 = php_gtk_button_new("Btn3 Funcion");

$grid = php_gtk_grid_new(3, 1);
php_gtk_container_add($window, $grid);
php_gtk_grid_attach($grid, $btn1, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $btn2, 0, 1, 1, 1);
php_gtk_grid_attach($grid, $btn3, 0, 2, 1, 1);

// Dos callbacks anónimos diferentes
php_gtk_signal_connect($btn1, "clicked", function($id) {
    echo "ANON_1 - ID:" . $id . " TIME:" . time() . "\n";
});

php_gtk_signal_connect($btn2, "clicked", function($id) {
    echo "ANON_2 - ID:" . $id . " TIME:" . time() . "\n";
});

// Una función con nombre
function func_nombre($id) {
    echo "NOMBRADA - ID:" . $id . " TIME:" . time() . "\n";
}
php_gtk_signal_connect($btn3, "clicked", 'func_nombre');

php_gtk_widget_show($window);
php_gtk_start_main_loop();
?>