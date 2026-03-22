

## 🔹 `enum` en C++

### ¿Qué es?

Un `enum` define un **tipo de dato propio basado en constantes enteras**.

```cpp
enum Color {
    ROJO,
    VERDE,
    AZUL
};
```

### ¿Crea una clase?

❌ **No crea una clase**

✔ Crea un **tipo enumerado** (tipo de dato definido por el usuario)

---

## 🔹 Tipo interno

Por defecto:

```cpp
ROJO  = 0
VERDE = 1
AZUL  = 2
```

Pero podés asignar valores:

```cpp
enum Error {
    OK = 0,
    FAIL = 1,
    TIMEOUT = 100
};
```

---

## 🔹 Uso como variable

```cpp
Color miColor = VERDE;
```

---

## 🔹 ¿Se puede modificar o ampliar después?

❌ **No**

Un `enum` es:

* **Estático**
* **Cerrado**
* Definido en tiempo de compilación

No podés hacer esto:

```cpp
// ❌ inválido
agregar NUEVO_COLOR a Color;
```

---

## 🔹 Variante moderna: `enum class` (C++11+)

```cpp
enum class Estado {
    APAGADO,
    ENCENDIDO
};
```

### Ventajas:

```cpp
Estado e = Estado::ENCENDIDO;
```

* Evita colisiones de nombres
* Tipado más fuerte (no se convierte implícitamente a int)
