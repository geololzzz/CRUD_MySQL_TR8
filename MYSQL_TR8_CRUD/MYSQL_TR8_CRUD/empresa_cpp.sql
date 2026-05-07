CREATE DATABASE empresa_cpp;

USE empresa_cpp;

CREATE TABLE empleados(
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombre VARCHAR(100),
    puesto VARCHAR(100),
    salario FLOAT
);