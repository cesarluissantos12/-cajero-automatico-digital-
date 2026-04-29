#include <stdio.h>

#include <string.h>

#include <stdlib.h>
/* Limites del sistema */
#define MAX_USUARIOS    5
#define MAX_HISTORIAL   50
#define MAX_INTENTOS    3

/* Estructura para guardar cada transaccion realizada en la sesion */
typedef struct {
    char descripcion[60];  /* Nombre de la operacion (deposito, retiro, etc.) */
    double monto;          /* Cantidad de dinero involucrada */
    double saldo_final;    /* Saldo de la cuenta despues de la operacion */
} Transaccion;

/* Estructura que representa la cuenta de un usuario */
typedef struct {
    char usuario[30];      /* Nombre de usuario para iniciar sesion */
    char contrasena[30];   /* Contrasena de acceso */
    char nombre[30];       /* Nombre completo del titular */
    double saldo;          /* Dinero disponible en la cuenta */
    int bloqueado;         /* 1 = cuenta bloqueada, 0 = cuenta activa */
    Transaccion historial[MAX_HISTORIAL]; /* Lista de transacciones de la sesion */
    int num_transacciones; /* Cuantas transacciones se han hecho en la sesion */
} Cuenta;

/* Limpia la pantalla segun el sistema operativo */
void limpiar_pantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Imprime una linea de un caracter repetido n veces */
void linea(char c, int n) {
    for (int i = 0; i < n; i++) printf("%c", c);
    printf("\n");
}

/* Muestra el encabezado del cajero en pantalla */
void encabezado() {
    linea('=', 48);
    printf("        CAJERO AUTOMATICO DIGITAL\n");
    printf("           Banco Digital S.A.\n");
    linea('=', 48);
}

/* Lee un numero entero del teclado de forma segura.
   Si el usuario escribe algo que no es un numero, lo vuelve a pedir. */
int leer_entero() {
    int n;
    while (scanf("%d", &n) != 1) {
        while (getchar() != '\n');
        printf("  Entrada invalida, ingrese un numero: ");
    }
    while (getchar() != '\n');
    return n;
}

/* Lee un numero decimal del teclado de forma segura.
   Si el usuario escribe algo invalido, lo vuelve a pedir. */
double leer_monto() {
    double n;
    while (scanf("%lf", &n) != 1) {
        while (getchar() != '\n');
        printf("  Monto invalido, ingrese un numero: ");
    }
    while (getchar() != '\n');
    return n;
}

/* Agrega una nueva transaccion al historial de la cuenta.
   Recibe la cuenta, una descripcion de la operacion y el monto. */
void guardar_transaccion(Cuenta *c, char *desc, double monto) {
    if (c->num_transacciones >= MAX_HISTORIAL) return;
    int i = c->num_transacciones;
    strncpy(c->historial[i].descripcion, desc, 59);
    c->historial[i].monto      = monto;
    c->historial[i].saldo_final = c->saldo;
    c->num_transacciones++;
}

/* Muestra en pantalla el saldo actual de la cuenta */
void ver_saldo(Cuenta *c) {
    limpiar_pantalla();
    encabezado();
    printf("  CONSULTA DE SALDO\n");
    linea('-', 48);
    printf("  Titular : %s\n", c->nombre);
    printf("  Saldo   : $ %.2f\n", c->saldo);
    linea('=', 48);
    printf("  Presione ENTER para continuar...");
    getchar();
}

/* Permite al usuario agregar dinero a su cuenta.
   Valida que el monto ingresado sea mayor a cero. */
void depositar(Cuenta *c) {
    limpiar_pantalla();
    encabezado();
    printf("  DEPOSITO\n");
    linea('-', 48);
    printf("  Saldo actual: $ %.2f\n\n", c->saldo);
    printf("  Monto a depositar: $ ");
    double monto = leer_monto();

    if (monto <= 0) {
        printf("\n  El monto debe ser mayor a cero.\n");
    } else {
        c->saldo += monto;
        guardar_transaccion(c, "Deposito", monto);
        printf("\n  Deposito exitoso.\n");
        printf("  Monto depositado : $ %.2f\n", monto);
        printf("  Nuevo saldo      : $ %.2f\n", c->saldo);
    }

    linea('=', 48);
    printf("  Presione ENTER para continuar...");
    getchar();
}

/* Permite al usuario sacar dinero de su cuenta.
   Verifica que haya saldo suficiente antes de hacer el retiro. */
void retirar(Cuenta *c) {
    limpiar_pantalla();
    encabezado();
    printf("  RETIRO\n");
    linea('-', 48);
    printf("  Saldo actual: $ %.2f\n\n", c->saldo);
    printf("  Monto a retirar: $ ");
    double monto = leer_monto();

    if (monto <= 0) {
        printf("\n  El monto debe ser mayor a cero.\n");
    } else if (monto > c->saldo) {
        /* No se permite retirar mas de lo que hay en la cuenta */
        printf("\n  Fondos insuficientes.\n");
        printf("  Saldo disponible : $ %.2f\n", c->saldo);
    } else {
        c->saldo -= monto;
        guardar_transaccion(c, "Retiro", monto);
        printf("\n  Retiro exitoso.\n");
        printf("  Monto retirado : $ %.2f\n", monto);
        printf("  Nuevo saldo    : $ %.2f\n", c->saldo);
    }

    linea('=', 48);
    printf("  Presione ENTER para continuar...");
    getchar();
}

/* Muestra todas las operaciones realizadas durante la sesion actual */
void ver_historial(Cuenta *c) {
    limpiar_pantalla();
    encabezado();
    printf("  HISTORIAL DE TRANSACCIONES\n");
    linea('-', 48);

    if (c->num_transacciones == 0) {
        printf("  No hay transacciones en esta sesion.\n");
    } else {
        printf("  %-25s %8s %10s\n", "Operacion", "Monto", "Saldo");
        linea('-', 48);
        for (int i = 0; i < c->num_transacciones; i++) {
            printf("  %-25s %8.2f %10.2f\n",
                c->historial[i].descripcion,
                c->historial[i].monto,
                c->historial[i].saldo_final);
        }
    }

    linea('=', 48);
    printf("  Presione ENTER para continuar...");
    getchar();
}

/* Permite al usuario cambiar su contrasena.
   Primero verifica la contrasena actual, luego pide la nueva dos veces
   para confirmar que no haya errores al escribirla. */
void cambiar_contrasena(Cuenta *c) {
    char actual[30], nueva[30], confirmar[30];

    limpiar_pantalla();
    encabezado();
    printf("  CAMBIO DE CONTRASENA\n");
    linea('-', 48);

    printf("  Contrasena actual    : ");
    scanf("%29s", actual);
    while (getchar() != '\n');

    /* Si la contrasena actual no es correcta, se cancela la operacion */
    if (strcmp(actual, c->contrasena) != 0) {
        printf("\n  Contrasena incorrecta. Operacion cancelada.\n");
        linea('=', 48);
        printf("  Presione ENTER para continuar...");
        getchar();
        return;
    }

    printf("  Nueva contrasena     : ");
    scanf("%29s", nueva);
    while (getchar() != '\n');

    printf("  Confirmar contrasena : ");
    scanf("%29s", confirmar);
    while (getchar() != '\n');

    /* Si las dos contrasenas nuevas no coinciden, se cancela la operacion */
    if (strcmp(nueva, confirmar) != 0) {
        printf("\n  Las contrasenas no coinciden. Operacion cancelada.\n");
        linea('=', 48);
        printf("  Presione ENTER para continuar...");
        getchar();
        return;
    }

    strncpy(c->contrasena, nueva, 29);
    guardar_transaccion(c, "Cambio de contrasena", 0);
    printf("\n  Contrasena actualizada correctamente.\n");
    linea('=', 48);
    printf("  Presione ENTER para continuar...");
    getchar();
}

/* Muestra un resumen al cerrar sesion con el total de operaciones
   realizadas y el saldo con el que termina el usuario */
void resumen_sesion(Cuenta *c) {
    limpiar_pantalla();
    encabezado();
    printf("  RESUMEN DE SESION\n");
    linea('-', 48);
    printf("  Titular            : %s\n", c->nombre);
    printf("  Operaciones        : %d\n", c->num_transacciones);
    printf("  Saldo final        : $ %.2f\n", c->saldo);
    linea('-', 48);
    printf("  Gracias por usar el Cajero Digital.\n");
    linea('=', 48);
}

/* Muestra el menu principal y ejecuta la opcion que elija el usuario.
   El menu se repite hasta que el usuario seleccione la opcion Salir. */
void menu(Cuenta *c) {
    int opcion;
    do {
        limpiar_pantalla();
        encabezado();
        printf("  Bienvenido, %s\n", c->nombre);
        linea('-', 48);
        printf("  1. Consultar saldo\n");
        printf("  2. Depositar\n");
        printf("  3. Retirar\n");
        printf("  4. Historial de transacciones\n");
        printf("  5. Cambiar contrasena\n");
        printf("  6. Salir\n");
        linea('-', 48);
        printf("  Seleccione una opcion: ");
        opcion = leer_entero();

        switch (opcion) {
            case 1: ver_saldo(c);          break;
            case 2: depositar(c);          break;
            case 3: retirar(c);            break;
            case 4: ver_historial(c);      break;
            case 5: cambiar_contrasena(c); break;
            case 6: resumen_sesion(c);     break;
            default:
                printf("\n  Opcion no valida.\n");
                printf("  Presione ENTER para continuar...");
                getchar();
                break;
        }
    } while (opcion != 6);
}

/* Maneja el inicio de sesion del usuario.
   Busca el usuario ingresado, verifica la contrasena y controla
   los intentos fallidos. Si se llega a 3 intentos, bloquea la cuenta.
   Devuelve un puntero a la cuenta si el login fue exitoso, o NULL si fallo. */
Cuenta* login(Cuenta cuentas[], int total) {
    char usuario[30], contrasena[30];
    int intentos = 0;

    while (intentos < MAX_INTENTOS) {
        limpiar_pantalla();
        encabezado();
        printf("  INICIO DE SESION\n");
        linea('-', 48);

        /* Avisa cuantos intentos quedan si ya hubo un fallo */
        if (intentos > 0) {
            printf("  Datos incorrectos. Intentos restantes: %d\n\n",
                MAX_INTENTOS - intentos);
        }

        printf("  Usuario    : ");
        scanf("%29s", usuario);
        while (getchar() != '\n');

        printf("  Contrasena : ");
        scanf("%29s", contrasena);
        while (getchar() != '\n');

        /* Busca el usuario en la lista de cuentas registradas */
        for (int i = 0; i < total; i++) {
            if (strcmp(usuario, cuentas[i].usuario) == 0) {

                /* Si la cuenta ya esta bloqueada, no permite el acceso */
                if (cuentas[i].bloqueado) {
                    limpiar_pantalla();
                    encabezado();
                    printf("  Cuenta bloqueada. Contacte al banco.\n");
                    linea('=', 48);
                    return NULL;
                }

                /* Si la contrasena es correcta, permite el acceso */
                if (strcmp(contrasena, cuentas[i].contrasena) == 0) {
                    return &cuentas[i];
                }
                break;
            }
        }
        intentos++;
    }

    /* Si se agotaron los intentos, bloquea la cuenta del usuario */
    for (int i = 0; i < total; i++) {
        if (strcmp(usuario, cuentas[i].usuario) == 0) {
            cuentas[i].bloqueado = 1;
        }
    }

    limpiar_pantalla();
    encabezado();
    printf("  Cuenta bloqueada por intentos fallidos.\n");
    printf("  Contacte al administrador del banco.\n");
    linea('=', 48);
    return NULL;
}

/* Funcion principal: carga los usuarios de prueba, ejecuta el login
   y si el acceso es exitoso abre el menu principal del cajero. */
int main() {
    Cuenta cuentas[MAX_USUARIOS];
    int total = 5;

    /* Carga de usuarios con sus datos y saldo inicial */
    strcpy(cuentas[0].usuario, "admin");   strcpy(cuentas[0].contrasena, "admin123");
    strcpy(cuentas[0].nombre, "Administrador");
    cuentas[0].saldo = 10000.00; cuentas[0].bloqueado = 0; cuentas[0].num_transacciones = 0;

    strcpy(cuentas[1].usuario, "juan");    strcpy(cuentas[1].contrasena, "juan456");
    strcpy(cuentas[1].nombre, "Juan Perez");
    cuentas[1].saldo = 2500.00; cuentas[1].bloqueado = 0; cuentas[1].num_transacciones = 0;

    strcpy(cuentas[2].usuario, "maria");   strcpy(cuentas[2].contrasena, "maria789");
    strcpy(cuentas[2].nombre, "Maria Garcia");
    cuentas[2].saldo = 1000.00; cuentas[2].bloqueado = 0; cuentas[2].num_transacciones = 0;

    strcpy(cuentas[3].usuario, "carlos");  strcpy(cuentas[3].contrasena, "carlos321");
    strcpy(cuentas[3].nombre, "Carlos Lopez");
    cuentas[3].saldo = 750.00; cuentas[3].bloqueado = 0; cuentas[3].num_transacciones = 0;

    strcpy(cuentas[4].usuario, "ana");     strcpy(cuentas[4].contrasena, "ana2026");
    strcpy(cuentas[4].nombre, "Ana Martinez");
    cuentas[4].saldo = 3200.00; cuentas[4].bloqueado = 0; cuentas[4].num_transacciones = 0;

    /* Ejecuta el login y si es exitoso abre el menu */
    Cuenta *activa = login(cuentas, total);
    if (activa != NULL) {
        menu(activa);
    }

    return 0;
}