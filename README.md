# Cajero Automatico Digital

## Descripcion del sistema

Este programa simula el funcionamiento basico de un cajero automatico. Permite a usuarios previamente registrados iniciar sesion con su usuario y contrasena para realizar operaciones sobre su cuenta bancaria. El sistema valida las credenciales, restringe el acceso a usuarios no autorizados y mantiene el saldo actualizado durante toda la sesion.


---

## Funcionalidades implementadas

- Inicio de sesion con usuario y contrasena
- Restriccion de acceso a usuarios no registrados
- Consulta de saldo disponible
- Deposito de dinero a la cuenta
- Retiro de dinero con validacion de fondos suficientes
- El sistema permanece activo hasta que el usuario seleccione Salir

---

## Instrucciones para compilar

Se necesita tener instalado GCC. Desde la terminal, ubicarse en la carpeta del proyecto y ejecutar:

```bash
gcc -o cajero cajero.c -std=c99
```

En Windows con MinGW:

```bash
gcc -o cajero.exe cajero.c -std=c99
```

---

## Instrucciones para ejecutar

En Linux o macOS:

```bash
./cajero
```

En Windows:

```bash
cajero.exe
```

Al iniciar el programa se pedira usuario y contrasena. Usar cualquiera de los usuarios de la siguiente tabla.

---

## Usuarios de prueba

| Usuario | Contrasena | Nombre | Saldo inicial |
|---|---|---|---|
| admin | admin123 | Administrador | $10,000.00 |
| juan | juan456 | Juan Perez | $2,500.00 |
| maria | maria789 | Maria Garcia | $1,000.00 |
| carlos | carlos321 | Carlos Lopez | $750.00 |
| ana | ana2026 | Ana Martinez | $3,200.00 |

---

## Mejoras realizadas

### Historial de transacciones
Se agrego un registro de todas las operaciones realizadas durante la sesion activa. El usuario puede consultar este historial desde el menu en cualquier momento. Cada entrada muestra el tipo de operacion, el monto y el saldo resultante.

Se considero necesario porque en un cajero real el usuario siempre puede ver un comprobante o resumen de lo que hizo.

### Bloqueo por intentos fallidos

Si el usuario ingresa credenciales incorrectas 3 veces seguidas, la cuenta queda bloqueada y no permite mas intentos de acceso.

Se agrego como medida de seguridad para evitar que alguien intente adivinar la contrasena de otra persona por fuerza bruta.

### Cambio de contrasena

El usuario puede cambiar su contrasena desde el menu. El sistema primero verifica la contrasena actual y luego pide la nueva dos veces para confirmar que no haya errores al escribirla.

Se incluyo porque es una funcion basica de seguridad que todo sistema bancario debe tener.

### Resumen de sesion al salir

Cuando el usuario elige la opcion Salir, el sistema muestra un resumen con el numero de operaciones realizadas y el saldo final de la cuenta antes de cerrar la sesion.

Se agrego para darle al usuario un cierre claro e informativo de su sesion, similar a lo que hacen los cajeros fisicos modernos.git add README.md