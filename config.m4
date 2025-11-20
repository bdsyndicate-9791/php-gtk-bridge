PHP_ARG_ENABLE(php-gtk-bridge, whether to enable php-gtk-bridge support,
[  --enable-php-gtk-bridge     Enable php-gtk-bridge support])

if test "$PHP_PHP_GTK_BRIDGE" != "no"; then
  PHP_REQUIRE_CXX()
  
  # Buscar GTK
  PKG_CHECK_MODULES([GTK3], [gtk+-3.0], [
    PHP_EVAL_INCLINE($GTK3_CFLAGS)
    PHP_EVAL_LIBLINE($GTK3_LIBS, PHP_GTK_BRIDGE_SHARED_LIBADD)
  ], [
    AC_MSG_ERROR([gtk+-3.0 not found])
  ])
  
  PHP_SUBST(PHP_GTK_BRIDGE_SHARED_LIBADD)
  PHP_ADD_LIBRARY(stdc++, 1, PHP_GTK_BRIDGE_SHARED_LIBADD)
  PHP_NEW_EXTENSION(php_gtk_bridge, extension.cpp core.cpp widgets.cpp, $ext_shared)
fi