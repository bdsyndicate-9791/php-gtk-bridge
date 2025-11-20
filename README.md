# PHP-GTK Bridge Extension

Una extensión de PHP para crear interfaces gráficas con GTK+3 usando código PHP.

## Estado actual de la extensión

- ✅ Soporte estable para widgets básicos
- ✅ Funciona con funciones nombradas como callbacks
- ⚠️ Problemas conocidos con callbacks anónimos y closures
- ✅ Compilación exitosa en sistemas compatibles con GTK+3

## Compilación e instalación

### Requisitos previos

Antes de compilar la extensión, asegúrate de tener instalados los siguientes paquetes:

```bash
sudo apt-get install php-dev libgtk-3-dev
```

### Compilación

1. Navega al directorio del proyecto:
```bash
cd php-gtk-bridge
```

2. Copia los archivos fuente a la raíz del proyecto:
```bash
cp src/*.cpp src/*.hpp .
```

3. Configura la extensión:
```bash
phpize
./configure --enable-php-gtk-bridge
```

4. Compila:
```bash
make
```

Esto generará el archivo `modules/php_gtk_bridge.so`.

### Instalación

1. Copia el archivo compilado al directorio de extensiones de PHP:
```bash
sudo cp modules/php_gtk_bridge.so /usr/lib/php/20220829/
```
(Nota: la ruta puede variar según tu versión de PHP)

2. Agrega la extensión a tu archivo php.ini:
```ini
extension=php_gtk_bridge.so
```

3. Reinicia tu servidor web o servicio PHP para cargar la extensión.

## Widgets disponibles

La extensión actualmente soporta los siguientes widgets:

- `php_gtk_window_new(title, width, height)` - Ventana principal
- `php_gtk_button_new(label)` - Botón con etiqueta
- `php_gtk_entry_new()` - Campo de entrada de texto
- `php_gtk_textview_new()` - Área de texto multilinea
- `php_gtk_grid_new(rows, cols)` - Contenedor de rejilla
- `php_gtk_label_new(text)` - Etiqueta de texto
- `php_gtk_combobox_new()` - Lista desplegable
- `php_gtk_checkbox_new(label)` - Casilla de verificación
- `php_gtk_radiobutton_new(label)` - Botón de radio
- `php_gtk_spinbutton_new()` - Control numérico con flechas
- `php_gtk_progressbar_new()` - Barra de progreso

## Funciones de manipulación

- `php_gtk_init()` - Inicializa GTK
- `php_gtk_signal_connect(widget_id, signal_name, callback_function)` - Conecta señales a funciones
- `php_gtk_widget_show(widget_id)` - Muestra un widget
- `php_gtk_start_main_loop()` - Inicia el bucle principal de eventos
- `php_gtk_container_add(container_id, widget_id)` - Añade un widget a un contenedor
- `php_gtk_grid_attach(grid_id, widget_id, left, top, width, height)` - Coloca un widget en una rejilla
- `php_gtk_entry_set_text(entry_id, text)` y `php_gtk_entry_get_text(entry_id)` - Manipula texto en campos de entrada
- `php_gtk_textview_set_text(textview_id, text)` y `php_gtk_textview_get_text(textview_id)` - Manipula texto en áreas de texto
- `php_gtk_checkbox_set_active(check_id, active)` y `php_gtk_checkbox_get_active(check_id)` - Manipula casillas de verificación
- `php_gtk_spinbutton_set_value(spin_id, value)` y `php_gtk_spinbutton_get_value(spin_id)` - Manipula controles numéricos
- `php_gtk_progressbar_set_fraction(progress_id, fraction)` y `php_gtk_progressbar_get_fraction(progress_id)` - Manipula barras de progreso

## Importante: Uso de callbacks

⚠️ **ADVERTENCIA CRÍTICA SOBRE CALLBACKS ANÓNIMOS** ⚠️

**NO utilices funciones anónimas (closures) como callbacks** en esta extensión, ya que provocan comportamientos inesperados y pueden causar fallos de segmentación.

✅ **CORRECTO**: Usa funciones nombradas como callbacks:

```php
// Definir una función con nombre
function mi_callback($widget_id) {
    echo "Widget ID: $widget_id\n";
}

// Conectar la señal usando el nombre de la función
php_gtk_signal_connect($button_id, "clicked", 'mi_callback');
```

❌ **INCORRECTO**: No uses funciones anónimas:

```php
// ESTO PROVOCA ERRORES - NO USAR
php_gtk_signal_connect($button_id, "clicked", function($widget_id) {
    echo "Widget ID: $widget_id\n";
});
```

Los callbacks anónimos actualmente causan confusión en la extensión y hacen que diferentes widgets ejecuten el mismo callback en lugar del callback específico para cada widget. Usa siempre funciones nombradas como callbacks para garantizar el correcto funcionamiento de la extensión.

## Ejemplos

Consulta los archivos de ejemplo incluidos para ver cómo usar la extensión sin usar funciones anónimas:

- `examples/ejemplo_sin_anonimos.php` - Ejemplo básico con callbacks nombrados
- `examples/ejemplo_avanzado_sin_anonimos.php` - Ejemplo más complejo con callbacks nombrados
- `examples/ejemplo_formulario_sin_anonimos.php` - Ejemplo de formulario con callbacks nombrados

## Licencia

MIT License