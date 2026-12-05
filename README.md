# Geometry Dash Español

Mod de Geode para ofrecer una localización configurable al español (España).

> **Estado: motor de traducción inicial (v0.2.0).** El proyecto carga catálogos JSON, aplica los ajustes de categoría y expone funciones para traducir cadenas y nombres de niveles. La conexión con las etiquetas y pantallas reales del juego todavía debe añadirse mediante hooks específicos.

## Motor de traducción

- Carga los catálogos de interfaz y niveles desde los recursos empaquetados.
- Traducción por clave y por texto original.
- Traducción de niveles oficiales y conocidos por nombre.
- Interruptores independientes para cada categoría.
- Si una categoría está desactivada o no hay coincidencia, conserva el texto original.
- Los catálogos se cargan al iniciar el mod y pueden recargarse durante la sesión.

## API C++

Incluye src/TranslationEngine.hpp y utiliza, por ejemplo:

```cpp
auto& tr = gdes::TranslationEngine::get();
auto button = tr.translateText("Play", gdes::Category::MainMenu);
auto level = tr.translateLevel("Bloodbath", gdes::Category::FamousLevels);
```

## Compilar

```sh
geode build
geode build -p android64
```

Se necesita Geode CLI y el SDK correspondiente. Para Android también se requiere Android NDK.

## Estado

- [x] Estructura inicial y ajustes.
- [x] Carga de catálogos JSON.
- [x] Motor por claves y texto original.
- [x] Resolución de nombres de niveles oficiales y conocidos.
- [ ] Hooks para conectar el motor con las etiquetas reales de Geometry Dash.
- [ ] Traducción de interfaces de Geode.
- [ ] Integración de Comfortaa y glifos españoles.
- [ ] Compilación y pruebas en Windows y Android.

El motor no modifica los datos ni la jugabilidad de los niveles.
