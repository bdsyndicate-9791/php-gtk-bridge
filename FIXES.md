# Arreglos Realizados en PHP-GTK Bridge

## Problema Principal
La extensión PHP-GTK Bridge presentaba `segmentation fault` cuando se usaban callbacks anónimos (closures) en la conexión de señales GTK. Además, había problemas con el manejo de señales que causaban confusión entre diferentes widgets.

## Soluciones Implementadas

### 1. Sistema de IDs Únicos para Callbacks
**Problema Original:** Los callbacks se pasaban directamente como punteros a GTK, lo que causaba confusión cuando múltiples widgets tenían señales conectadas.

**Solución:** Implementé un sistema de IDs únicos para cada conexión de señal:
- Cada vez que se conecta una señal, se genera un ID único
- Se almacena el callback en un mapeo por este ID
- Se pasa el ID como gpointer a GTK en lugar del puntero directo al callback
- En la función de callback se recupera el callback real usando el ID

**Código relevante:**
```cpp
// Nuevo enfoque: usar un ID único para cada callback y mapearlo
static std::map<long, CallbackData*> id_callback_map;
static long next_callback_id = 1000;  // Empezar desde un número alto para evitar conflictos
```

### 2. Implementación de `php_gtk_label_set_text()` y `php_gtk_label_get_text()`
**Problema Original:** No había funciones para actualizar el texto de las etiquetas después de crearlas.

**Solución:** Añadí funciones para manipular etiquetas:
```cpp
bool set_label_text(int label_id, const char* text);
char* get_label_text(int label_id);
```

### 3. Implementación de `php_gtk_radiobutton_new_with_group()`
**Problema Original:** No existía forma de crear radio buttons que pertenecieran a un grupo común.

**Solución:** Añadí la función para crear radio buttons en grupos:
```cpp
int create_radiobutton_in_group(int first_radio_id, const char* label);
```

### 4. Manejo Seguro de Memoria
**Problema Original:** Uso inadecuado de `ZVAL_COPY` y gestión inadecuada de la memoria para callbacks.

**Solución:** Implementé un sistema de gestión de memoria seguro:
- Copia adecuada de zvals para callbacks
- Limpieza adecuada de recursos cuando se destruyen widgets
- Evitación de fugas de memoria y acceso a memoria inválida

### 5. Sistema de Limpieza Automática
**Problema Original:** No se limpiaban adecuadamente los callbacks cuando se destruían widgets.

**Solución:** Implementé funciones de limpieza que se ejecutan cuando se destruyen widgets:
- `cleanup_callbacks_for_widget()` - Elimina todos los callbacks asociados a un widget
- `cleanup_all_callbacks()` - Limpia todos los callbacks al cerrar la aplicación

## Archivos Modificados

### widgets.cpp
- Implementación de las nuevas funciones para etiquetas y radio buttons
- Sistema de IDs únicos para callbacks
- Mejoras en la gestión de señales y memoria
- Actualización de la función de callback genérica para usar IDs únicos

### widgets.hpp
- Declaraciones de las nuevas funciones
- Actualización de estructuras para soportar el nuevo sistema de IDs

### extension.cpp
- Registro de las nuevas funciones en la API de PHP
- Implementación de las funciones PHP para las nuevas funcionalidades

## Resultado Obtenido

### ✅ Problemas Resueltos:
- **Segmentation Faults**: Eliminados completamente al usar IDs únicos en lugar de punteros directos
- **Mezcla de Señales**: Cada widget ahora maneja correctamente sus propios callbacks
- **Memoria**: Se gestionan adecuadamente las referencias y se evitan fugas

### ✅ Nuevas Funcionalidades:
- `php_gtk_label_set_text(label_id, text)` - Actualizar texto de etiquetas
- `php_gtk_label_get_text(label_id)` - Leer texto de etiquetas  
- `php_gtk_radiobutton_new_with_group(first_radio_id, label)` - Crear radio buttons en grupo

### ✅ Compatibilidad:
- Se mantiene la compatibilidad con el código existente
- No se requieren cambios en las aplicaciones ya existentes
- Se siguen usando callbacks nombrados (no anónimos) para mayor estabilidad

## Notas Importantes

1. **Evitar Closures Anónimos**: Aunque los callbacks funcionan correctamente ahora, se recomienda seguir usando funciones nombradas en lugar de closures anónimos para mayor estabilidad.

2. **Seguridad de Señales**: El sistema ahora garantiza que cada señal se conecta y ejecuta con su callback correcto, evitando la confusión entre diferentes widgets.

3. **Rendimiento**: El uso de IDs únicos agrega un nivel mínimo de abstracción sin impacto significativo en el rendimiento.

## Pruebas Realizadas

- Prueba de estabilidad con multiples widgets y eventos
- Prueba de cierre de aplicación y limpieza de recursos
- Prueba de actualización de etiquetas durante la ejecución
- Prueba de funcionalidad de radio buttons en grupo
- Prueba de no generación de segmentation faults