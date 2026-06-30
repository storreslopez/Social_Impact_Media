$ErrorActionPreference = "Stop"

$raiz = Split-Path -Parent $PSScriptRoot
$bin = Join-Path $PSScriptRoot "bin"
$trabajoE2E = Join-Path $PSScriptRoot "trabajo_e2e"
$programa = Join-Path $bin "social_impact_media.exe"
$testModulos = Join-Path $bin "test_modulos.exe"
$inspector = Join-Path $bin "inspeccionar_e2e.exe"

New-Item -ItemType Directory -Force -Path $bin | Out-Null
New-Item -ItemType Directory -Force -Path $trabajoE2E | Out-Null

function Compilar {
    param(
        [string] $Fuente,
        [string] $Salida
    )

    g++ $Fuente -Wall -Wextra -pedantic -o $Salida
    if ($LASTEXITCODE -ne 0) {
        throw "Fallo la compilacion de $Fuente."
    }
}

Write-Host "Compilando programa principal..."
Compilar (Join-Path $raiz "main.cpp") $programa

Write-Host "Compilando pruebas de modulos..."
Compilar (Join-Path $PSScriptRoot "test_modulos.cpp") $testModulos

Write-Host "Compilando inspector E2E..."
Compilar (Join-Path $PSScriptRoot "inspeccionar_e2e.cpp") $inspector

Write-Host "`nEjecutando pruebas de modulos..."
Push-Location $PSScriptRoot
& $testModulos
if ($LASTEXITCODE -ne 0) {
    throw "Fallaron las pruebas de modulos."
}
Pop-Location

Remove-Item -Force -ErrorAction SilentlyContinue (Join-Path $trabajoE2E "publicaciones.dat")
Remove-Item -Force -ErrorAction SilentlyContinue (Join-Path $trabajoE2E "metricas_publicacion.dat")

$entrada = @(
    "abc",
    "1",
    "0",
    "101",
    "   ",
    "Ana Maria",
    "4",
    "1",
    "0",
    "2",
    "-1",
    "50001",
    "100",
    "-3",
    "10",
    "-5",
    "50",
    "S",
    "101",
    "102",
    "Luis Perez",
    "2",
    "1",
    "0",
    "0",
    "0",
    "S",
    "103",
    "Carla Ruiz",
    "3",
    "3",
    "200",
    "20",
    "100",
    "N",
    "2",
    "A",
    "101",
    "B",
    "1",
    "C",
    "2",
    "D",
    "ana maria",
    "E",
    "150",
    "50",
    "F",
    "3",
    "4",
    "5"
)

Write-Host "`nEjecutando prueba end-to-end de consola..."
Push-Location $trabajoE2E
$salida = $entrada | & $programa 2>&1
$codigoPrograma = $LASTEXITCODE
$salida | Set-Content -Encoding UTF8 (Join-Path $trabajoE2E "salida_e2e.txt")
Pop-Location

if ($codigoPrograma -ne 0) {
    throw "El programa principal termino con codigo $codigoPrograma."
}

function Verificar-Salida {
    param(
        [string] $Nombre,
        [string] $Patron
    )

    if ($salida -match $Patron) {
        Write-Host "[OK] $Nombre"
    } else {
        throw "No se encontro en la salida: $Nombre"
    }
}

Verificar-Salida "rechazo entrada no numerica" "Entrada"
Verificar-Salida "rechazo codigo duplicado" "existe una publicaci"
Verificar-Salida "consulta por codigo muestra Ana Maria" "Ana Maria"
Verificar-Salida "consulta por red total Facebook" "Total de publicaciones de Facebook: 1"
Verificar-Salida "consulta por tipo muestra impacto video" "Impacto Total de Video: 500.00"
Verificar-Salida "consulta por rango invertido incluye Carla Ruiz" "Carla Ruiz"
Verificar-Salida "reporte general se imprimio" "REPORTE GENERAL DE PUBLICACIONES"
Verificar-Salida "estadisticas se imprimieron" "ESTADISTICAS"
Verificar-Salida "porcentaje Facebook correcto" "33.33%"

Write-Host "`nInspeccionando archivos binarios generados por el flujo E2E..."
Push-Location $trabajoE2E
& $inspector
if ($LASTEXITCODE -ne 0) {
    throw "Fallaron las verificaciones de archivos E2E."
}
Pop-Location

Write-Host "`nTODAS LAS PRUEBAS PASARON."
