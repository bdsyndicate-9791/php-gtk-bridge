<?php
// Probar eventos específicos de botones
php_gtk_init();

$window = php_gtk_window_new("Test Botones", 300, 200);

$btn1 = php_gtk_button_new("Botón 1");
$btn2 = php_gtk_button_new("Botón 2");
$chk = php_gtk_checkbox_new("Checkbox");

$grid = php_gtk_grid_new(3, 1);
php_gtk_container_add($window, $grid);
php_gtk_grid_attach($grid, $btn1, 0, 0, 1, 1);
php_gtk_grid_attach($grid, $btn2, 0, 1, 1, 1);
php_gtk_grid_attach($grid, $chk, 0, 2, 1, 1);

// Conectar eventos con mensajes únicos para distinguir
php_gtk_signal_connect($btn1, "clicked", function($widget_id) {
    echo "BOTON1_CLICK ID:" . $widget_id . "\n";
});

php_gtk_signal_connect($btn2, "clicked", function($widget_id) {
    echo "BOTON2_CLICK ID:" . $widget_id . "\n";
});

php_gtk_signal_connect($chk, "toggled", function($widget_id) {
    $state = php_gtk_checkbox_get_active($widget_id) ? "ON" : "OFF";
    echo "CHK_TOGGLED ID:" . $widget_id . " STATE:" . $state . "\n";
});

php_gtk_widget_show($window);
php_gtk_start_main_loop();
?>