<?php
// Probar el comportamiento con diferentes tipos de callbacks

php_gtk_init();

$window = php_gtk_window_new("Test Callbacks", 300, 200);

$btn1 = php_gtk_button_new("Btn Anonimo");
$btn2 = php_gtk_button_new("Btn Variable");
$btn3 = php_gtk_button_new("Btn Funcion");

$grid = php_gtk_grid_new(3, 1);
php_gtk_container_add($window, $grid);
php_gtk_grid_attach($grid, $btn1, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $btn2, 0, 1, 1, 1);
php_gtk_grid_attach($grid, $btn3, 0, 2, 1, 1);

// Prueba 1: Callback anónimo directo
php_gtk_signal_connect($btn1, "clicked", function($id) {
    echo "ANONIMO_DIRECTO - ID:" . $id . "\n";
});

// Prueba 2: Callback anónimo en variable
$callback_var = function($id) {
    echo "ANONIMO_VARIABLE - ID:" . $id . "\n";
};
php_gtk_signal_connect($btn2, "clicked", $callback_var);

// Prueba 3: Función nombrada
function named_callback($id) {
    echo "FUNCION_NOMBRADA - ID:" . $id . "\n";
}
php_gtk_signal_connect($btn3, "clicked", 'named_callback');

php_gtk_widget_show($window);
php_gtk_start_main_loop();
?>