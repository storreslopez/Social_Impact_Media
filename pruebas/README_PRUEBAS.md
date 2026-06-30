# Suite de pruebas

Esta carpeta contiene pruebas separadas de `main.cpp`, como recomienda el README del proyecto.

## Ejecutar todo

Desde PowerShell, en la raíz del proyecto:

```powershell
.\pruebas\ejecutar_pruebas.ps1
```

La suite compila:

- El programa principal.
- Pruebas directas de módulos.
- Un inspector binario para validar los archivos generados por el flujo end-to-end.

## Cobertura incluida

- Catálogos fijos de redes sociales y tipos de contenido.
- Comparación de nombres y cadenas vacías.
- Fórmulas de puntaje, CPC, CPI y RD.
- Casos con denominador cero.
- Escritura y lectura binaria de publicaciones.
- Escritura y lectura binaria de métricas.
- Rechazo de métricas sin publicación relacionada.
- Detección de códigos duplicados.
- Flujo completo de consola con entradas inválidas, registro, consultas, reporte, estadísticas y salida.
- Verificación de que los `.dat` generados por el flujo completo tienen la cantidad y métricas esperadas.
