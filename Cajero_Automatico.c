#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define TOTAL_USUARIOS 4
#define MAX_CADENA 50

// Funciones
int Cajero_Existe(const char usuario_tarjeta[], char numero_tarjeta[][MAX_CADENA], int total_usuarios);
void Cajero_Datos(int usuario_indice, char nombre[][MAX_CADENA], double saldo[]);
double Usuarios_Retiro(int usuario_indice, char nombre[][MAX_CADENA], double saldo[], double efectivo_disponible);
void Usuarios_Depositos(int usuario_indice, char nombre[][MAX_CADENA], double saldo[]);
void Usuarios_Transferencia(int usuario_indice, char nombre[][MAX_CADENA], double saldo[], char numero_tarjeta[][MAX_CADENA], int total_usuarios);
void Usuarios_NuevoNIP(int usuario_indice, char nip[][MAX_CADENA]);
void limpiarBuffer();

// Main
int main() {
    char numero_tarjeta[TOTAL_USUARIOS][MAX_CADENA] = {
        "12345678",
        "87654321",
        "12348765",
        "56784312"
    };
    char nip[TOTAL_USUARIOS][MAX_CADENA] = {
        "6776",
        "0114",
        "0912",
        "4312"
    };
    double saldo[TOTAL_USUARIOS] = {
        1000.0,
        1100.0,
        700.0,
        300.0
    };
    char nombre[TOTAL_USUARIOS][MAX_CADENA] = {
        "Marisol Dominguez",
        "John Pork",
        "Andres Obrador",
        "Karla Panini"
    };

    int sesion_operacion = 0;
    int sesion_identificador = -1;
    double sesion_efectivo = 200000.0;
    double monto_retirado = 0.0;
    char sesion_tarjeta[MAX_CADENA];
    char sesion_nip[MAX_CADENA];
    bool acceso_concedido = false;

    printf("======================= Cajero Automático =======================\n");

    // Bucle de validación de credenciales
    while (!acceso_concedido) {
        printf("Ingrese el número de tarjeta:\n");
        scanf("%49s", sesion_tarjeta);
        limpiarBuffer();

        sesion_identificador = Cajero_Existe(sesion_tarjeta, numero_tarjeta, TOTAL_USUARIOS);

        printf("Ingrese su NIP:\n");
        scanf("%49s", sesion_nip);
        limpiarBuffer();

        if (sesion_identificador != -1 && strcmp(nip[sesion_identificador], sesion_nip) == 0) {
            acceso_concedido = true;
        } else {
            printf("Número de tarjeta o NIP inválidos. Intente de nuevo.\n\n");
        }
    }

    // Menú principal de operaciones
    while (sesion_operacion != 6) {
        printf("======================= Seleccione =======================\n");
        printf("Número de tarjeta: %s\n", numero_tarjeta[sesion_identificador]);
        printf("Usuario: %s\n\n", nombre[sesion_identificador]);
        printf("1. Consultar Saldo\n");
        printf("2. Retiro de efectivo\n");
        printf("3. Depósito\n");
        printf("4. Transferencia\n");
        printf("5. Cambio de NIP\n");
        printf("6. Cerrar sesión\n");
        
        if (scanf("%d", &sesion_operacion) != 1) {
            sesion_operacion = 0; 
        }
        limpiarBuffer();

        switch (sesion_operacion) {
            case 1:
                Cajero_Datos(sesion_identificador, nombre, saldo);
                break;
            case 2:
                monto_retirado = Usuarios_Retiro(sesion_identificador, nombre, saldo, sesion_efectivo);
                sesion_efectivo -= monto_retirado;
                break;
            case 3:
                Usuarios_Depositos(sesion_identificador, nombre, saldo);
                break;
            case 4:
                Usuarios_Transferencia(sesion_identificador, nombre, saldo, numero_tarjeta, TOTAL_USUARIOS);
                break;
            case 5:
                Usuarios_NuevoNIP(sesion_identificador, nip);
                break;
            case 6:
                printf("Muchas gracias por su preferencia.\n");
                break;
            default:
                printf("Opción inválida.\n");
                break;
        }

        if (sesion_operacion != 6) {
            printf("--- Presione Enter para continuar ---\n");
            getchar(); 
        }
    }

    return 0;
}

// =========================================================
// DEFINICIÓN DE FUNCIONES
// =========================================================
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int Cajero_Existe(const char usuario_tarjeta[], char numero_tarjeta[][MAX_CADENA], int total_usuarios) {
    int id = -1;
    for (int i = 0; i < total_usuarios; i++) {
        if (strcmp(usuario_tarjeta, numero_tarjeta[i]) == 0) {
            id = i;
        }
    }
    return id;
}

void Cajero_Datos(int usuario_indice, char nombre[][MAX_CADENA], double saldo[]) {
    printf("Usuario/a: %s\n", nombre[usuario_indice]);
    printf("Saldo disponible: $%.2f\n", saldo[usuario_indice]);
}

double Usuarios_Retiro(int usuario_indice, char nombre[][MAX_CADENA], double saldo[], double efectivo_disponible) {
    int contador = 1;
    double cantidad_retiro = 0.0;

    while (contador < 3) {
        printf("Usuario/a: %s\n", nombre[usuario_indice]);
        printf("Saldo disponible: $%.2f\n", saldo[usuario_indice]);
        printf("Ingrese la cantidad a retirar:\n");
        scanf("%lf", &cantidad_retiro);
        limpiarBuffer();

        if (cantidad_retiro >= 1 && cantidad_retiro <= efectivo_disponible && cantidad_retiro <= saldo[usuario_indice]) {
            saldo[usuario_indice] -= cantidad_retiro;
            printf("¡Retiro exitoso!\n");
            contador = 3; // Para salir del bucle
        } else {
            printf("¡Cantidad inválida! Debe ser entre $1 y su saldo disponible.\n");
            contador++;
            cantidad_retiro = 0.0;
        }
    }

    if (contador == 3 && cantidad_retiro == 0.0) {
        printf("Usted ha superado el límite de intentos.\n");
    }

    return cantidad_retiro;
}

void Usuarios_Depositos(int usuario_indice, char nombre[][MAX_CADENA], double saldo[]) {
    int contador = 1;
    double cantidad_deposito = 0.0;

    while (contador < 3) {
        printf("Usuario/a: %s\n", nombre[usuario_indice]);
        printf("Saldo disponible: $%.2f\n", saldo[usuario_indice]);
        printf("Ingrese la cantidad a depositar:\n");
        scanf("%lf", &cantidad_deposito);
        limpiarBuffer();

        if (cantidad_deposito > 0 && cantidad_deposito < 10000) {
            saldo[usuario_indice] += cantidad_deposito;
            printf("¡Depósito exitoso!\n");
            contador = 3;
        } else {
            printf("La cantidad debe estar entre $0 y $10,000.\n");
            contador++;
        }
    }

    if (contador == 3 && (cantidad_deposito <= 0 || cantidad_deposito >= 10000)) {
        printf("Usted ha superado el límite de intentos.\n");
    }
}

void Usuarios_Transferencia(int usuario_indice, char nombre[][MAX_CADENA], double saldo[], char numero_tarjeta[][MAX_CADENA], int total_usuarios) {
    int contador = 1, contador_monto, usuario_transferencia_id = -1;
    char usuario_transferencia[MAX_CADENA];
    double cantidad_transferencia = 0.0;

    while (contador < 3) {
        printf("Usuario/a: %s\n", nombre[usuario_indice]);
        printf("Saldo disponible: $%.2f\n", saldo[usuario_indice]);
        printf("Ingrese la cuenta destino:\n");
        scanf("%49s", usuario_transferencia);
        limpiarBuffer();

        usuario_transferencia_id = Cajero_Existe(usuario_transferencia, numero_tarjeta, total_usuarios);

        if (usuario_transferencia_id != -1 && usuario_transferencia_id != usuario_indice) {
            contador_monto = 1;
            while (contador_monto < 3) {
                printf("Ingrese la cantidad a transferir:\n");
                scanf("%lf", &cantidad_transferencia);
                limpiarBuffer();

                if (cantidad_transferencia > 0 && cantidad_transferencia <= saldo[usuario_indice]) {
                    saldo[usuario_indice] -= cantidad_transferencia;
                    saldo[usuario_transferencia_id] += cantidad_transferencia;

                    printf("¡Transferencia exitosa!\n");
                    printf("El/la señor/a: %s\n", nombre[usuario_indice]);
                    printf("Ha transferido $%.2f al usuario: %s\n", cantidad_transferencia, nombre[usuario_transferencia_id]);

                    contador_monto = 3;
                    contador = 3;
                } else {
                    printf("La cantidad es menor o igual a 0 o supera su saldo actual.\n");
                    contador_monto++;
                }
            }
            // Si falló los intentos del monto, salimos también del bucle principal
            if (contador != 3) {
                printf("Usted ha superado el límite de intentos para el monto.\n");
                contador = 3; 
            }
        } else {
            printf("Número de cuenta inválido o intentó transferirse a sí mismo.\n");
            contador++;
        }
    }

    if (contador == 3 && usuario_transferencia_id == -1) {
        printf("Usted ha superado el límite de intentos.\n");
    }
}

void Usuarios_NuevoNIP(int usuario_indice, char nip[][MAX_CADENA]) {
    int contador = 1, contador_nuevo;
    char usuario_nip[MAX_CADENA], nuevo_nip[MAX_CADENA];

    while (contador < 3) {
        printf("Ingrese su NIP actual:\n");
        scanf("%49s", usuario_nip);
        limpiarBuffer();

        if (strcmp(usuario_nip, nip[usuario_indice]) == 0) {
            contador_nuevo = 1;
            while (contador_nuevo < 3) {
                printf("Ingrese el nuevo NIP (4 dígitos):\n");
                scanf("%49s", nuevo_nip);
                limpiarBuffer();

                if (strlen(nuevo_nip) == 4) {
                    strcpy(nip[usuario_indice], nuevo_nip);
                    printf("El NIP ha sido cambiado exitosamente.\n");
                    contador_nuevo = 3;
                    contador = 3;
                } else {
                    printf("El nuevo NIP debe ser de cuatro caracteres [XXXX].\n");
                    contador_nuevo++;
                }
            }
            // Si falló los intentos del nuevo NIP, salimos del bucle principal
            if (contador != 3) {
                printf("Usted superó el límite de intentos para el nuevo NIP.\n");
                contador = 3;
            }
        } else {
            printf("NIP incorrecto.\n");
            contador++;
        }
    }

    if (contador == 3 && strcmp(usuario_nip, nip[usuario_indice]) != 0) {
        printf("Usted superó el límite de intentos.\n");
    }
}