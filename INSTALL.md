# Instalación de PHP-GTK Bridge

## Requisitos del Sistema

### Distribución Linux
- **Debian-based**: Ubuntu 20.04+, Debian 11+, Linux Mint 20+
- **Red Hat-based**: RHEL 8+, CentOS 8+, Fedora 35+, Rocky Linux 8+
- **Slackware**: 15.0+
- **Arch Linux**: Rolling release

### Dependencias
```bash
# Debian/Ubuntu
sudo apt-get install build-essential php8.1-dev php8.1-cli libgtk-3-dev pkg-config

# Red Hat/Fedora
sudo dnf install gcc gcc-c++ php-devel php-cli gtk3-devel pkg-config

# Slackware (slackpkg o sbopkg)
sudo slackpkg install gcc gcc-g++ php gtk+3

# Arch Linux
sudo pacman -S base-devel php gtk3 pkg-config
```

## Compilación

### 1. Configurar el entorno de build
```bash
# Clonar el repositorio
git clone https://gitlab.com/bytedogssyndicate1/php-gtk-bridge.git
cd php-gtk-bridge

# Ejecutar autogen para generar configure (si es necesario)
./autogen.sh

# Configurar para tu instalación de PHP específica
./configure --with-php-config=/usr/bin/php-config
```

**Para Slackware**:
```bash
./configure --with-php-config=/usr/sbin/php-config --enable-gtk3
```

**Para Debian/Ubuntu**:
```bash
./configure --with-php-config=/usr/bin/php-config --enable-gtk3 --with-pkg-config
```

**Para Red Hat/Fedora**:
```bash
./configure --with-php-config=/usr/bin/php-config --enable-gtk3
```

### 2. Compilar la extensión
```bash
# Compilar
make

# Verificar que no hay errores
make test  # Opcional: ejecutar tests si están disponibles
```

### 3. Instalar
```bash
# Instalar como root
sudo make install

# O con doas (Slackware)
doas make install
```

### 4. Habilitar la extensión
```bash
# Crear archivo de configuración para PHP
echo "extension=php_gtk_bridge.so" | sudo tee /etc/php/conf.d/php-gtk-bridge.ini

# Reiniciar PHP CLI y servidor web
sudo systemctl restart php8.1-fpm  # Para FPM
sudo systemctl restart apache2      # Para Apache
sudo systemctl restart nginx        # Para Nginx
```

### 5. Verificar instalación
```bash
# Verificar que la extensión está cargada
php -m | grep php_gtk_bridge

# Ejecutar demo básico
php examples/example_full.php
```

## Problemas Comunes

### Error: "Cannot find php-config"
```bash
# Encontrar php-config
which php-config
sudo ./configure --with-php-config=/usr/bin/php-config
```

### Error de GTK3
```bash
# Ubuntu/Debian
sudo apt-get install libgtk-3-dev

# Red Hat/Fedora
sudo dnf install gtk3-devel

# Arch Linux
sudo pacman -S gtk3
```

### Error de permisos (Slackware)
```bash
# Con doas
doas make install

# Con sudo tradicional
sudo make install
```

### Error de compilación con PHP 8.2+
```bash
# Si hay incompatibilidades con Zend API, verificar versión
php --version

# Usar flags de compatibilidad
export CXXFLAGS="-std=c++17 -DZEND_COMPILE_OPTIMIZATION_LEVEL=0"
./configure --with-php-config=/usr/bin/php-config
make clean && make
```

## Verificación Post-Instalación

### Test básico
```php
<?php
// test_installation.php
if (!php_gtk_init()) {
    die("Error: PHP-GTK Bridge no está instalado correctamente\n");
}

echo "✓ PHP-GTK Bridge instalado correctamente\n";
echo "✓ GTK disponible\n";

// Crear ventana simple para test
$window = php_gtk_window_new("Test Installation", 400, 300);
echo "✓ Widgets funcionando\n";

php_gtk_widget_show($window);
echo "✓ Renderizado funcionando\n";

echo "Instalación completada exitosamente!\n";
?>
```

```bash
php test_installation.php
```

## Desinstalación

```bash
cd php-gtk-bridge
sudo make uninstall
sudo rm /etc/php/conf.d/php-gtk-bridge.ini
```

## Soporte Multi-Usuario

Para instalación en sistemas multi-usuario:

1. **Instalación global** (recomendado):
   ```bash
   sudo make install  # Sistema-wide
   ```

2. **Instalación local** (solo para desarrollo):
   ```bash
   ./configure --with-php-config=/usr/bin/php-config --enable-static=no
   make
   cp modules/php_gtk_bridge.so ~/php_modules/
   ```

## Notas para Desarrolladores

### Flags de compilación para debugging
```bash
export CXXFLAGS="-g -O0 -DDEBUG"
./configure --with-php-config=/usr/bin/php-config --enable-debug
make clean && make
```

### Compilación para producción
```bash
export CXXFLAGS="-O2 -DNDEBUG"
./configure --with-php-config=/usr/bin/php-config --disable-debug
make clean && make
```

### Testing cross-distribution
```bash
# Docker para testing
docker run -it debian:11 bash
# [install dependencies and compile]

docker run -it ubuntu:22.04 bash  
# [install dependencies and compile]

docker run -it fedora:37 bash
# [install dependencies and compile]
```

---

**Nota**: Esta extensión está en fase **ALPHA**. Solo recomendada para desarrolladores experimentados que puedan compilar desde código fuente.

Para soporte o reportes de bugs, crear issue en: https://gitlab.com/bytedogssyndicate1/php-gtk-bridge