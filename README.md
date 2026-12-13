# Lista de objetos en C++: laboratorio de informática

**Estudiante:** Wilmen Baez  
**Matrícula:** 2025-2381

## Descripción del caso

El laboratorio de informática del Centro Educativo Los Sabios controla sus computadoras en un cuaderno y a veces asigna equipos que están ocupados o dañados. Este programa de consola resuelve el problema con una clase `Computadora` que registra los equipos y controla su uso.

La clase tiene cinco atributos privados (`codigo`, `marca`, `memoriaRAM`, `disponible` y `danada`), un constructor que recibe código, marca y RAM, y los equipos se guardan en un `vector<Computadora>` mediante `push_back()`.

## Datos de entrada

| Dato | Tipo | Validación |
|---|---|---|
| Cantidad de equipos | entero | mínimo 3 |
| Código del equipo | texto | no vacío ni repetido |
| Marca | texto | no vacía |
| Memoria RAM (GB) | entero | mayor que cero |
| Opciones de menú y número del equipo | entero | deben existir |

## Proceso

1. Se pide la cantidad de equipos y los datos de cada uno. Cada objeto se agrega al vector con `push_back()`. Todo equipo inicia disponible y sin daños.
2. El menú principal permite elegir un equipo, mostrar todos o salir.
3. Sobre el equipo elegido se ejecutan las operaciones:

| Método | Condición para realizarse | Efecto |
|---|---|---|
| `asignar()` | disponible y sin daños | queda ocupado |
| `liberar()` | ocupado | queda disponible |
| `reportarDano()` | sin daño reportado | queda dañado |
| `reparar()` | dañado | queda sin daños |
| `mostrarInformacion()` | ninguna | muestra los datos del equipo |
| `setMemoriaRAM()` | valor mayor que cero | cambia la RAM |

Los atributos `disponible` y `danada` tienen método `get`, pero no `set`: solo cambian con las operaciones anteriores, para que no se puedan saltar las reglas.

El daño y el uso se registran por separado: si un equipo ocupado se daña, sigue ocupado hasta que se libere, y no puede volver a asignarse hasta que se repare.

## Salida

- Información de un equipo o de todos: código, marca, RAM, uso (Libre u Ocupado) y si está dañado.
- Mensajes de confirmación cuando una operación se realiza.
- Mensajes claros cuando no se puede realizar, por ejemplo: `No se puede asignar: el equipo PC-02 esta danado.`

## Capturas del programa

### 1. Registro de equipos con validaciones
![Registro de equipos](captura1_registro.png)

### 2. Asignar un equipo y rechazar una segunda asignación
![Asignar equipo](captura2_asignar.png)

### 3. Reportar un daño y rechazar la asignación
![Equipo dañado](captura3_equipo_danado.png)

### 4. Listado de todos los equipos
![Listado de equipos](captura4_listado.png)

## Cómo ejecutar

```bash
g++ main.cpp -o laboratorio
./laboratorio
```

En Windows se ejecuta con `laboratorio.exe`. También se puede abrir `main.cpp` en Dev-C++ o Code::Blocks y compilar desde ahí.
