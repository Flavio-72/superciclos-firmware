Perfecto, enfoque claro. Voy directo a lo técnico y preciso.

---

## 🔹 `#pragma` en C++

`#pragma` es una **directiva del preprocesador**. No es parte del lenguaje C++ estándar en sí, sino una forma de dar **instrucciones específicas al compilador**.

### Uso general:

```cpp
#pragma instruccion
```

### Ejemplos comunes:

```cpp
#pragma once
```

* Evita múltiples inclusiones de un mismo header (`.h` o `.hpp`)
* Es una alternativa moderna a:

```cpp
#ifndef MI_HEADER_H
#define MI_HEADER_H
// código
#endif
```

```cpp
#pragma pack(1)
```

* Controla el alineamiento de memoria de estructuras

```cpp
#pragma warning(disable: 4996)
```

* Desactiva warnings (específico de compiladores como MSVC)

### Importante:

* **No es portable al 100%** → depende del compilador (GCC, Clang, MSVC)
* El estándar dice: si el compilador no lo reconoce, lo ignora
