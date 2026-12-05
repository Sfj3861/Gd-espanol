# Geometry Dash Español

Mod de Geode para ofrecer una localización configurable al español (España).

> **Estado: integración inicial de UI (v0.3.0).** El motor carga los catálogos y ahora intercepta etiquetas bitmap de Cocos2d para sustituir coincidencias exactas. La clasificación contextual de cada pantalla y la traducción de interfaces de Geode siguen pendientes.

## Motor e integración de UI

- Carga catálogos JSON desde los recursos del mod.
- Traducción por clave, texto original y nombre de nivel.
- Hook de `CCLabelBMFont::initWithString` para traducir etiquetas al crearse.
- Hook de `CCLabelBMFont::setString` para traducir etiquetas al actualizarse.
- Solo cambia cadenas exactas presentes en el catálogo; no traduce nombres desconocidos.
- Si no existe coincidencia o la categoría está desactivada, conserva el texto original.

**Limitación actual:** Cocos2d no informa al hook de qué pantalla procede cada etiqueta. Por eso el motor comprueba las categorías de interfaz habilitadas, pero todavía no puede garantizar una separación contextual perfecta entre menú, ajustes, editor y otras pantallas. Los nombres de niveles se gestionarán mediante hooks específicos de sus capas, no mediante la traducción genérica de etiquetas.

## API C++

```cpp
auto& tr = gdes::TranslationEngine::get();
auto labelText = tr.translateUI("Play");
auto levelName = tr.translateLevel("Bloodbath", gdes::Category::FamousLevels);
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
- [x] Catálogo inicial de niveles oficiales y conocidos.
- [x] Hook de creación y actualización de etiquetas bitmap.
- [ ] Hooks contextuales por pantalla.
- [ ] Hooks específicos para nombres de niveles.
- [ ] Traducción de interfaces internas de Geode.
- [ ] Integración de Comfortaa y glifos españoles.
- [ ] Compilación y pruebas en Windows y Android.

El mod no modifica los datos ni la jugabilidad de los niveles.
