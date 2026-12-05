# Geometry Dash Español

Mod de Geode para ofrecer una localización configurable al español (España).

> **Estado: v0.4.0 — integración contextual inicial.** El motor carga los catálogos, traduce las etiquetas de tres capas concretas y conecta los nombres de niveles oficiales y de comunidad.

## Integración contextual de interfaz

- `MenuLayer::init`: aplica únicamente la categoría **Menú principal**.
- `OptionsLayer::customSetup`: aplica únicamente la categoría **Ajustes**.
- `EditorUI::init`: aplica únicamente la categoría **Editor**.
- Cada hook recorre las etiquetas bitmap descendientes de su propia capa y consulta una única categoría.
- Se ha eliminado el hook global de `CCLabelBMFont`, que mezclaba categorías y podía traducir etiquetas de pantallas no deseadas.
- Los textos que no estén en el catálogo permanecen sin cambios.

## Nombres de niveles

- `LevelPage::init`: traduce la etiqueta de nombre de las páginas de niveles oficiales usando exclusivamente el ajuste **Niveles oficiales**.
- `LevelCell::loadFromLevel`: conecta las celdas de las listas con el catálogo de niveles oficiales y conocidos.
- Se traduce una etiqueta únicamente si coincide exactamente con un nombre del catálogo.
- Los nombres de creadores y otros textos de las celdas se conservan.
- Los ajustes **Niveles oficiales** y **Niveles conocidos de la comunidad** se comprueban por separado.
- El catálogo actual contiene los 22 niveles oficiales principales y cinco niveles conocidos de la comunidad. No es una traducción automática de todos los niveles publicados.

## Spritesheets y fuentes

Para los nombres de nivel que se muestran como etiquetas `CCLabelBMFont`, no hace falta editar el spritesheet: el nombre es texto renderizado por el juego y se sustituye desde los hooks de `LevelPage` y `LevelCell`. Solo necesitaremos editar recursos gráficos si encontramos palabras que estén dibujadas directamente dentro de una imagen. Comfortaa sigue pendiente de integración.

## API C++

```cpp
auto& tr = gdes::TranslationEngine::get();
auto menuText = tr.translateText("Play", gdes::Category::MainMenu);
auto settingsText = tr.translateText("Music", gdes::Category::Settings);
auto editorText = tr.translateText("Build", gdes::Category::Editor);
auto levelName = tr.translateAnyLevel("Bloodbath");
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
- [x] Hook contextual del menú principal.
- [x] Hook contextual de ajustes.
- [x] Hook contextual del editor.
- [x] Hook de nombres oficiales en `LevelPage::init`.
- [x] Hook de nombres conocidos en `LevelCell::loadFromLevel`.
- [x] Eliminado el hook global que mezclaba categorías.
- [ ] Hooks para logros, mensajes y pantallas adicionales.
- [ ] Traducción de interfaces internas de Geode.
- [ ] Integración de Comfortaa y glifos españoles.
- [ ] Ampliar el catálogo de niveles conocidos.
- [ ] Compilación y pruebas en Windows y Android.

El mod no modifica los datos ni la jugabilidad de los niveles.