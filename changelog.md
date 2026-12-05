# Registro de cambios

## v0.4.0
- Conectado el catálogo de niveles oficiales a `LevelPage::init`.
- Conectado el catálogo de niveles conocidos a `LevelCell::loadFromLevel`.
- Las etiquetas solo se traducen cuando coinciden con nombres presentes en el catálogo.
- Separadas las traducciones del menú principal, ajustes y editor mediante hooks de sus capas.
- Cada pantalla consulta exclusivamente su categoría.
- Eliminado el hook global de `CCLabelBMFont`, que no podía determinar la pantalla de origen.
- Actualizados README y metadatos de versión.

**Pendiente:** compilar y probar en Geometry Dash 2.2091 para Windows y Android. La integración de Comfortaa y otras pantallas aún no está terminada.

## v0.3.0
- Conectado el motor a CCLabelBMFont mediante hooks de creación y actualización.
- Las etiquetas consultan las traducciones exactas del catálogo.
- Añadida translateUI para comprobar las categorías de interfaz activadas.
- Se conserva el texto original cuando no hay coincidencia.

## v0.2.0
- Añadido el motor central de traducción.
- Carga de catálogos JSON.
- Traducción por clave y por texto original.
- Resolución de nombres de niveles oficiales y conocidos.
- Respeto de los ajustes individuales de cada categoría.

## v0.1.0
- Estructura inicial del proyecto.