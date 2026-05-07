#define _HAS_STD_BYTE 0

#include <mysql.h>
#include <iostream>
#include <string>

using namespace std;

int main()
{
    MYSQL* conector;

    int opcion;
    int id;
    string nombre, puesto;
    int salario;

    conector = mysql_init(0);

    conector = mysql_real_connect(
        conector,
        "localhost",
        "root",
        "1234",
        "empresa_cpp",
        3306,
        NULL,
        0
    );

    if (!conector)
    {
        cout << "ERROR MYSQL" << endl;
        return 0;
    }

    cout << "CONEXION EXITOSA\n" << endl;

    do
    {
        cout << "\n===== MENU CRUD =====" << endl;
        cout << "1. Insertar" << endl;
        cout << "2. Mostrar" << endl;
        cout << "3. Actualizar" << endl;
        cout << "4. Eliminar" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
        case 1:
        {
            cout << "\nIngrese nombre: ";
            getline(cin, nombre);

            cout << "Ingrese puesto: ";
            getline(cin, puesto);

            cout << "Ingrese salario: ";
            cin >> salario;
            cin.ignore();

            string consulta =
                "INSERT INTO empleados(nombre, puesto, salario) VALUES('" +
                nombre + "','" +
                puesto + "'," +
                to_string(salario) + ")";

            const char* q = consulta.c_str();

            int resultado = mysql_query(conector, q);

            if (resultado == 0)
            {
                cout << "DATOS INSERTADOS" << endl;
            }
            else
            {
                cout << "ERROR AL INSERTAR" << endl;
            }

            break;
        }

        case 2:
        {
            string consulta = "SELECT * FROM empleados";

            const char* q = consulta.c_str();

            int resultado = mysql_query(conector, q);

            if (resultado == 0)
            {
                MYSQL_RES* resultadoConsulta;
                MYSQL_ROW fila;

                resultadoConsulta = mysql_store_result(conector);

                while ((fila = mysql_fetch_row(resultadoConsulta)))
                {
                    cout << "ID: " << fila[0]
                        << " | Nombre: " << fila[1]
                        << " | Puesto: " << fila[2]
                        << " | Salario: " << fila[3]
                        << endl;
                }
            }
            else
            {
                cout << "ERROR AL LEER" << endl;
            }

            break;
        }

        case 3:
        {
            cout << "\nIngrese ID a actualizar: ";
            cin >> id;
            cin.ignore();

            cout << "Nuevo nombre: ";
            getline(cin, nombre);

            cout << "Nuevo puesto: ";
            getline(cin, puesto);

            cout << "Nuevo salario: ";
            cin >> salario;
            cin.ignore();

            string consulta =
                "UPDATE empleados SET nombre='" + nombre +
                "', puesto='" + puesto +
                "', salario=" + to_string(salario) +
                " WHERE id=" + to_string(id);

            const char* q = consulta.c_str();

            int resultado = mysql_query(conector, q);

            if (resultado == 0)
            {
                cout << "DATOS ACTUALIZADOS" << endl;
            }
            else
            {
                cout << "ERROR AL ACTUALIZAR" << endl;
            }

            break;
        }

        case 4:
        {
            cout << "\nIngrese ID a eliminar: ";
            cin >> id;

            string consulta =
                "DELETE FROM empleados WHERE id=" + to_string(id);

            const char* q = consulta.c_str();

            int resultado = mysql_query(conector, q);

            if (resultado == 0)
            {
                cout << "DATOS ELIMINADOS" << endl;
            }
            else
            {
                cout << "ERROR AL ELIMINAR" << endl;
            }

            break;
        }

        case 5:
        {
            cout << "Saliendo..." << endl;
            break;
        }

        default:
        {
            cout << "Opcion invalida" << endl;
        }
        }

    } while (opcion != 5);

    mysql_close(conector);

    return 0;
}