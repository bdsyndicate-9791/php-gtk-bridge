<?php
/**
 * Ejemplo completo de uso de PHP-GTK con POO
 * Demostrando todos los widgets disponibles sin usar closures/anónimos
 */

class GtkApplication {
    private $window;
    private $main_grid;

    // Referencias a widgets para manipulación
    private $boton_guardar;
    private $boton_salir;
    private $campo_nombre;
    private $area_texto;
    private $combo_ciudades;
    private $casilla_activa;
    private $radio_hombre;
    private $radio_mujer;
    private $control_numero;
    private $barra_progreso;
    private $etiqueta_estado;

    public function __construct() {
        $this->inicializarGtk();
        $this->crearInterfaz();
        $this->conectarEventos();

        // Hacer que las referencias estén disponibles globalmente para los callbacks
        $this->asignarReferenciasGlobales();
    }

    private function inicializarGtk() {
        if (!php_gtk_init()) {
            throw new Exception("No se pudo inicializar GTK");
        }
        echo "GTK inicializado correctamente\n";
    }

    private function crearInterfaz() {
        // Crear ventana principal
        $this->window = php_gtk_window_new("Ejemplo POO Completo", 600, 500);

        // Crear contenedor principal
        $this->main_grid = php_gtk_grid_new(6, 4);
        php_gtk_container_add($this->window, $this->main_grid);

        // Crear y organizar todos los widgets
        $this->crearWidgets();
        $this->organizarWidgets();
    }

    private function crearWidgets() {
        // Etiqueta principal
        $titulo = php_gtk_label_new("Aplicación POO Completa - PHP-GTK");
        php_gtk_grid_attach($this->main_grid, $titulo, 0, 0, 4, 1);

        // Botones
        $this->boton_guardar = php_gtk_button_new("Guardar");
        $this->boton_salir = php_gtk_button_new("Salir");

        // Campo de entrada
        $this->campo_nombre = php_gtk_entry_new();
        $etiqueta_nombre = php_gtk_label_new("Nombre:");

        // Área de texto
        $this->area_texto = php_gtk_textview_new();
        $etiqueta_texto = php_gtk_label_new("Comentarios:");

        // Combo box
        $this->combo_ciudades = php_gtk_combobox_new();
        $etiqueta_ciudad = php_gtk_label_new("Ciudad:");

        // Añadir elementos al combo
        php_gtk_combobox_add_item($this->combo_ciudades, "Madrid");
        php_gtk_combobox_add_item($this->combo_ciudades, "Barcelona");
        php_gtk_combobox_add_item($this->combo_ciudades, "Valencia");
        php_gtk_combobox_set_active($this->combo_ciudades, 0);

        // Checkbox
        $this->casilla_activa = php_gtk_checkbox_new("Usuario Activo");

        // Radio buttons
        $this->radio_hombre = php_gtk_radiobutton_new("Hombre");
        $this->radio_mujer = php_gtk_radiobutton_new("Mujer"); // Por ahora usaré esta función hasta que reiniciar PHP reconozca la nueva

        $etiqueta_genero = php_gtk_label_new("Género:");

        // Spin button
        $this->control_numero = php_gtk_spinbutton_new();
        php_gtk_spinbutton_set_value($this->control_numero, 25);
        $etiqueta_numero = php_gtk_label_new("Edad:");

        // Progress bar
        $this->barra_progreso = php_gtk_progressbar_new();
        php_gtk_progressbar_set_fraction($this->barra_progreso, 0.3);
        $etiqueta_progreso = php_gtk_label_new("Progreso:");

        // Etiqueta de estado
        $this->etiqueta_estado = php_gtk_label_new("Estado: Listo");
    }

    private function organizarWidgets() {
        // Fila 0: Título
        php_gtk_grid_attach($this->main_grid, php_gtk_label_new("Aplicación POO Completa - PHP-GTK"), 0, 0, 4, 1);

        // Fila 1: Nombre
        php_gtk_grid_attach($this->main_grid, php_gtk_label_new("Nombre:"), 0, 1, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->campo_nombre, 1, 1, 2, 1);

        // Fila 2: Comentarios
        php_gtk_grid_attach($this->main_grid, php_gtk_label_new("Comentarios:"), 0, 2, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->area_texto, 1, 2, 2, 2);

        // Fila 3: Ciudad
        php_gtk_grid_attach($this->main_grid, php_gtk_label_new("Ciudad:"), 0, 4, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->combo_ciudades, 1, 4, 1, 1);

        // Fila 4: Activar usuario
        php_gtk_grid_attach($this->main_grid, $this->casilla_activa, 0, 5, 2, 1);

        // Fila 5: Género
        php_gtk_grid_attach($this->main_grid, php_gtk_label_new("Género:"), 2, 5, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->radio_hombre, 3, 5, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->radio_mujer, 4, 5, 1, 1);

        // Fila 6: Edad
        php_gtk_grid_attach($this->main_grid, php_gtk_label_new("Edad:"), 0, 6, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->control_numero, 1, 6, 1, 1);

        // Fila 6b: Progreso
        php_gtk_grid_attach($this->main_grid, php_gtk_label_new("Progreso:"), 2, 6, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->barra_progreso, 3, 6, 1, 1);

        // Fila 7: Botones
        php_gtk_grid_attach($this->main_grid, $this->boton_guardar, 0, 7, 1, 1);
        php_gtk_grid_attach($this->main_grid, $this->boton_salir, 1, 7, 1, 1);

        // Fila 8: Estado
        php_gtk_grid_attach($this->main_grid, $this->etiqueta_estado, 0, 8, 4, 1);

        // Rellenar el campo de texto
        php_gtk_entry_set_text($this->campo_nombre, "Juan Pérez");
        php_gtk_textview_set_text($this->area_texto, "Ejemplo de texto en el área de comentarios");
    }

    private function conectarEventos() {
        // Conectar eventos usando funciones nombradas como callbacks (no closures!)
        php_gtk_signal_connect($this->boton_guardar, "clicked", 'manejarGuardarCallback');
        php_gtk_signal_connect($this->boton_salir, "clicked", 'manejarSalirCallback');
        php_gtk_signal_connect($this->casilla_activa, "toggled", 'manejarToggleActivoCallback');
        php_gtk_signal_connect($this->combo_ciudades, "changed", 'manejarComboChangeCallback');
        php_gtk_signal_connect($this->control_numero, "value-changed", 'manejarNumeroChangeCallback');
    }

    private function asignarReferenciasGlobales() {
        // Asignar referencias globales para que estén disponibles en los callbacks
        $GLOBALS['app_instance'] = $this;
    }

    public function mostrar() {
        php_gtk_widget_show($this->window);
        echo "Interfaz mostrada. Iniciando bucle principal...\n";
        php_gtk_start_main_loop();
    }

    // Métodos getter para acceder a los widgets desde callbacks globales
    public function getBotonGuardar() { return $this->boton_guardar; }
    public function getBotonSalir() { return $this->boton_salir; }
    public function getCampoNombre() { return $this->campo_nombre; }
    public function getAreaTexto() { return $this->area_texto; }
    public function getComboCiudades() { return $this->combo_ciudades; }
    public function getCasillaActiva() { return $this->casilla_activa; }
    public function getRadioHombre() { return $this->radio_hombre; }
    public function getRadioMujer() { return $this->radio_mujer; }
    public function getControlNumero() { return $this->control_numero; }
    public function getBarraProgreso() { return $this->barra_progreso; }
    public function getEtiquetaEstado() { return $this->etiqueta_estado; }
}

// Definir callbacks como funciones nombradas (NO usar closures/anónimos!)
function manejarGuardarCallback($widget_id) {
    global $app_instance; // Acceder a la instancia para obtener referencias a widgets

    echo "Botón Guardar clicado (ID: $widget_id)\n";

    // Obtener datos del formulario usando getters
    $nombre = php_gtk_entry_get_text($app_instance->getCampoNombre());
    $comentarios = php_gtk_textview_get_text($app_instance->getAreaTexto());
    $ciudad = php_gtk_combobox_get_active_text($app_instance->getComboCiudades());
    $activo = php_gtk_checkbox_get_active($app_instance->getCasillaActiva());
    $hombre = php_gtk_radiobutton_get_active($app_instance->getRadioHombre());
    $numero = php_gtk_spinbutton_get_value($app_instance->getControlNumero());

    echo "Datos recogidos:\n";
    echo "  Nombre: $nombre\n";
    echo "  Comentarios: $comentarios\n";
    echo "  Ciudad: $ciudad\n";
    echo "  Activo: " . ($activo ? "Sí" : "No") . "\n";
    echo "  Género: " . ($hombre ? "Hombre" : "Mujer") . "\n";
    echo "  Número: $numero\n";

    // Actualizar barra de progreso
    php_gtk_progressbar_set_fraction($app_instance->getBarraProgreso(), min(1.0, $numero / 100.0));

    // Actualizar estado
    php_gtk_label_set_text($app_instance->getEtiquetaEstado(), "Guardado: " . date('H:i:s'));
}

function manejarSalirCallback($widget_id) {
    echo "Botón Salir clicado (ID: $widget_id)\n";
    echo "Cerrando aplicación...\n";
    exit(0);
}

function manejarToggleActivoCallback($widget_id) {
    global $app_instance;
    $activo = php_gtk_checkbox_get_active($widget_id);
    $estado = $activo ? "ACTIVADO" : "DESACTIVADO";
    echo "Casilla de verificación $estado (ID: $widget_id)\n";
    php_gtk_label_set_text($app_instance->getEtiquetaEstado(), "Casilla: $estado");
}

function manejarComboChangeCallback($widget_id) {
    global $app_instance;
    $texto = php_gtk_combobox_get_active_text($widget_id);
    echo "Combo seleccionado cambió a: $texto (ID: $widget_id)\n";
    php_gtk_label_set_text($app_instance->getEtiquetaEstado(), "Combo: $texto");
}

function manejarNumeroChangeCallback($widget_id) {
    global $app_instance;
    $valor = php_gtk_spinbutton_get_value($widget_id);
    echo "Número en spinbutton cambió a: $valor (ID: $widget_id)\n";

    // Actualizar barra de progreso proporcionalmente
    php_gtk_progressbar_set_fraction($app_instance->getBarraProgreso(), min(1.0, $valor / 100.0));
    php_gtk_label_set_text($app_instance->getEtiquetaEstado(), "Número: $valor%");
}

// Uso de la aplicación
try {
    echo "Iniciando aplicación POO con todos los widgets...\n";
    echo "NOTA: No se usan closures/anónimos para evitar problemas de señal\n\n";

    $app = new GtkApplication();
    $app->mostrar();

} catch (Exception $e) {
    echo "Error: " . $e->getMessage() . "\n";
    exit(1);
}

echo "Aplicación finalizada.\n";
?>