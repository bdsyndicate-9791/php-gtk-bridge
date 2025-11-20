<?php
// Prueba específica para callbacks anónimos directos

php_gtk_init();

$window = php_gtk_window_new("Test Anonimos", 300, 200);

$btn1 = php_gtk_button_new("Btn1");
$btn2 = php_gtk_button_new("Btn2");
$btn3 = php_gtk_button_new("Btn3");

$grid = php_gtk_grid_new(3, 1);
php_gtk_container_add($window, $grid);
php_gtk_grid_attach($grid, $btn1, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $btn2, 0, 1, 1, 1);
php_gtk_grid_attach($grid, $btn3, 0, 2, 1, 1);

// Cada uno con un callback anónimo diferente DIRECTO
php_gtk_signal_connect($btn1, "clicked", function($id) {
    echo "BTN1_CALLBACK - ID:" . $id . "\n";
});

php_gtk_signal_connect($btn2, "clicked", function($id) {
    echo "BTN2_CALLBACK - ID:" . $id . "\n";
});

php_gtk_signal_connect($btn3, "clicked", function($id) {
    echo "BTN3_CALLBACK - ID:" . $id . "\n";
});

php_gtk_widget_show($window);
php_gtk_start_main_loop();
?>