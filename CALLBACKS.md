# PHP-GTK Bridge - Seguridad de Callbacks

## ⚠️ WARNING CRÍTICO: NO USAR CLOSURES EN SIGNAL_CONNECT

### Problema
Las **closures/anonymous functions** en PHP pueden causar **segmentation faults** cuando se usan con `php_gtk_signal_connect()` debido a limitaciones en el Zend Engine API y la gestión de memoria entre C++ y PHP.

### ❌ INCORRECTO - Usar closures:
```php
<?php
php_gtk_init();

$window = php_gtk_window_new("Test", 400, 300);
$button = php_gtk_button_new("Click Me");

// ⚠️ ESTO PUEDE CAUSAR SEGMENTATION FAULT
php_gtk_signal_connect($button, "clicked", function($widget_id) {
    echo "Button clicked!\n";
    return true;
});

php_gtk_container_add($window, $button);
php_gtk_widget_show($window);
php_gtk_start_main_loop();
?>
```

### ✅ CORRECTO - Usar funciones nombradas:

```php
<?php
php_gtk_init();

// Definir función antes de usar
function on_button_click($widget_id) {
    echo "Button clicked safely!\n";
    return true;
}

function on_checkbox_toggled($widget_id) {
    $is_active = php_gtk_checkbox_get_active($widget_id);
    $state = $is_active ? "checked" : "unchecked";
    echo "Checkbox is now $state\n";
    return true;
}

// Conectar usando nombre de función
php_gtk_signal_connect($button, "clicked", "on_button_click");
php_gtk_signal_connect($checkbox, "toggled", "on_checkbox_toggled");
?>
```

### 📝 Patrón Recomendado

```php
<?php
class MyApplication {
    private $window;
    private $entry;
    private $button;
    
    public function __construct() {
        php_gtk_init();
        $this->createWindow();
        $this->setupCallbacks();
        $this->showWindow();
    }
    
    private function createWindow() {
        $this->window = php_gtk_window_new("Safe Callbacks", 500, 300);
        $this->entry = php_gtk_entry_new();
        $this->button = php_gtk_button_new("Process Input");
        
        $grid = php_gtk_grid_new(5, 2);
        php_gtk_container_add($this->window, $grid);
        
        php_gtk_grid_attach($grid, $this->entry, 0, 0, 1, 1);
        php_gtk_grid_attach($grid, $this->button, 0, 1, 1, 1);
    }
    
    private function setupCallbacks() {
        // ✅ Usar métodos como callbacks (más seguro que closures)
        php_gtk_signal_connect($this->button, "clicked", array($this, 'handleButtonClick'));
        php_gtk_signal_connect($this->entry, "activate", array($this, 'handleEntryActivate'));
    }
    
    public function handleButtonClick($widget_id) {
        $text = php_gtk_entry_get_text($this->entry);
        echo "Processing: $text\n";
        
        // Mostrar diálogo
        php_gtk_message_dialog($this->window, "Processed: $text");
        
        return true; // Importante: return true para signal handling
    }
    
    public function handleEntryActivate($widget_id) {
        $text = php_gtk_entry_get_text($widget_id);
        echo "Enter pressed with: $text\n";
        
        // Trigger button click programmatically
        php_gtk_button_clicked($this->button);
        
        return true;
    }
    
    private function showWindow() {
        php_gtk_widget_show($this->window);
        php_gtk_start_main_loop();
    }
}

// Ejecutar aplicación
$app = new MyApplication();
?>
```

### 🔧 Alternativa con Callbacks Estáticos

```php
<?php
class ButtonHandlers {
    public static function onSubmit($widget_id) {
        echo "Form submitted safely!\n";
        return true;
    }
    
    public static function onReset($widget_id) {
        echo "Form reset safely!\n";
        return true;
    }
}

// Usar callbacks estáticos
php_gtk_signal_connect($submit_button, "clicked", "ButtonHandlers::onSubmit");
php_gtk_signal_connect($reset_button, "clicked", "ButtonHandlers::onReset");
?>
```

### 📊 Comparación de Rendimiento

| Método | Seguridad | Rendimiento | Facilidad de Uso |
|--------|-----------|-------------|------------------|
| Closures | ❌ Inseguro | ❌ Crash | ✅ Fácil |
| Funciones nombradas | ✅ Seguro | ✅ Rápido | ✅ Fácil |
| Métodos de clase | ✅ Seguro | ✅ Rápido | ⚠️ Moderado |
| Estáticos | ✅ Seguro | ✅ Rápido | ⚠️ Moderado |

### 🎯 Ejemplos de Señales Que Pueden Causar Problemas

**Todas estas señales pueden fallar con closures:**
- `clicked` (Button, MenuItem)
- `toggled` (CheckBox, RadioButton)
- `changed` (ComboBox, Entry)
- `activate` (Entry, MenuItem)
- `value-changed` (SpinButton)
- `show`, `hide`, `destroy` (Window)

### ✅ Lista de Verificación

Antes de usar `php_gtk_signal_connect()`:

- [ ] ✅ Usar función nombrada en lugar de closure
- [ ] ✅ Return `true` en el callback para signal handling
- [ ] ✅ No crear/destruir widgets dentro del callback
- [ ] ✅ No usar `$this` sin estar en contexto de clase
- [ ] ✅ Mantener callbacks simples y rápidos

### 🚨 Debugging Segmentation Faults

Si experimentas crashes:

```bash
# Habilitar debug symbols
export CXXFLAGS="-g -O0"
./configure --enable-debug
make clean && make

# Ejecutar con GDB
gdb --args php examples/my_app.php
(gdb) run
(gdb) bt  # Backtrace cuando crash
```

### 📝 Resumen

**REGLA ORO**: 
```php
// ✅ SIEMPRE usar nombres de función
php_gtk_signal_connect($widget, "signal", "function_name");

// ❌ NUNCA usar closures/anonymous functions
php_gtk_signal_connect($widget, "signal", function($id) { /* ... */ });
```

Esta restricción es temporal y se resolverá en versiones futuras de la extensión.