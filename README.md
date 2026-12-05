# Geometry Dash Español

Mod de Geode para ofrecer una localización configurable al español (España) de Geometry Dash y de partes compatibles de Geode.

> **Estado: prototipo inicial (v0.1.0).** Esta primera estructura prepara el proyecto, los ajustes y los archivos de traducción. Todavía no intercepta ni reemplaza textos del juego: esa integración se implementará y probará por pantallas en siguientes versiones.

## Objetivos

- Traducción opcional y configurable de la interfaz de Geometry Dash.
- Categorías independientes para menús, ajustes, editor, logros y mensajes.
- Opciones separadas para niveles oficiales, niveles famosos y niveles de la comunidad.
- Compatibilidad con traducciones individuales por nivel.
- Fuente Comfortaa para los textos localizados, manteniendo intacto el logotipo «Geometry Dash».
- Compatibilidad objetivo con Geometry Dash 2.2091 y Geode 6.1.0, para Windows y Android.

## Estructura

- `src/`: punto de entrada y lógica C++.
- `resources/translations/es-ES.json`: primeras cadenas de interfaz.
- `resources/translations/levels.json`: catálogo inicial de niveles.
- `mod.json`: metadatos y ajustes visibles en Geode.

## Compilar

Con Geode CLI y el SDK correspondiente instalados:

```sh
geode build
geode build -p android64
```

Para Android también se necesita el Android NDK y las dependencias de SDK de Geode. Consulta la [guía oficial de creación y compilación](https://github.com/geode-sdk/docs/blob/main/getting-started/create-mod.md).

## Fuentes

Comfortaa se añadirá como recurso TTF cuando se incorpore el archivo de fuente con su licencia y atribución correspondientes. Geode puede convertir fuentes TTF/OTF en fuentes bitmap; el charset deberá incluir los caracteres españoles (áéíóúüñÁÉÍÓÚÜÑ).

## Traducciones de niveles

Cada entrada conserva el nombre original y su traducción. La traducción se aplicará solo si la categoría correspondiente está activada y existe una entrada compatible. Los identificadores, nombres de usuario y créditos de creadores no se modificarán.

## Estado de desarrollo

1. [x] Estructura inicial del repositorio.
2. [x] Ajustes configurables declarados en Geode.
3. [x] Catálogos iniciales de interfaz y niveles.
4. [ ] Integración real de traducciones en las pantallas.
5. [ ] Incorporar Comfortaa y comprobar glifos españoles.
6. [ ] Traducción de Geode y compatibilidad con mods externos.
7. [ ] Compilación y pruebas en Windows y Android.

Las traducciones de niveles de la comunidad se ampliarán progresivamente. No se modifican los archivos originales de los niveles ni su jugabilidad.
