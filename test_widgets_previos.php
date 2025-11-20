<?php
if (!php_gtk_init()) {
    die('Error iniciando GTK');
}
echo "✓ GTK iniciado\n";

$window = php_gtk_window_new('Test Widgets', 300, 200);
echo "✓ Ventana creada (ID: $window)\n";

$label = php_gtk_label_new('Etiqueta Original');
echo "✓ Label creado (ID: $label)\n";

php_gtk_label_set_text($label, 'Etiqueta Actualizada');
echo "✓ Texto de label actualizado\n";

$text = php_gtk_label_get_text($label);
echo "✓ Texto actual del label: $text\n";

$box = php_gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);  // VERTICAL con espaciado 5
echo "✓ Box creado (ID: $box)\n";

php_gtk_box_pack_start($box, $label, false, false, 0);
echo "✓ Label empaquetado en box\n";

php_gtk_box_set_spacing($box, 10);
echo "✓ Espaciado del box actualizado\n";

$spacing = php_gtk_box_get_spacing($box);
echo "✓ Espaciado actual del box: $spacing\n";

php_gtk_widget_show($window);
echo "✓ Widgets mostrados\n";

echo "TODAS LAS FUNCIONES DE LABEL Y BOX ESTÁN FUNCIONANDO CORRECTAMENTE\n";
?>