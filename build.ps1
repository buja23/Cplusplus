# ============================================================================
# PowerShell Build Script para Data Processor em C++17 (Windows)
# ============================================================================
#
# USO:
#   .\build.ps1                    (compila com argumentos default)
#   .\build.ps1 -Action build      (compila)
#   .\build.ps1 -Action run        (compila e executa)
#   .\build.ps1 -Action clean      (remove binários)
#   .\build.ps1 -Action rebuild    (limpa e recompila)
#
# EXEMPLOS:
#   PS> .\build.ps1
#   PS> .\build.ps1 -Action run
#   PS> .\build.ps1 -Action clean
#
# NOTA: Se receber erro de execução, execute:
#   Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
#
# ============================================================================

param (
    [ValidateSet('build', 'run', 'clean', 'rebuild', 'help')]
    [string]$Action = 'help',
    
    [ValidateSet('msvc', 'mingw', 'clang', 'auto')]
    [string]$Compiler = 'auto'
)

# Cores para output
$Colors = @{
    Error    = 'Red'
    Success  = 'Green'
    Warning  = 'Yellow'
    Info     = 'Cyan'
}

function Write-Status {
    param(
        [string]$Message,
        [string]$Type = 'Info'
    )
    $Color = $Colors[$Type] ?? 'White'
    Write-Host $Message -ForegroundColor $Color
}

# Configurações
$ProjectName = 'DataProcessor'
$SourceDir = 'src'
$IncludeDir = 'include'
$BuildDir = 'build'
$BinDir = 'bin'
$CppStandard = 'c++17'
$OptimizationLevel = 'O3'

# Detectar compilador
if ($Compiler -eq 'auto') {
    if (Get-Command cl.exe -ErrorAction SilentlyContinue) {
        $Compiler = 'msvc'
        Write-Status "[INFO] Compilador detectado: MSVC (cl.exe)" -Type Info
    }
    elseif (Get-Command g++.exe -ErrorAction SilentlyContinue) {
        $Compiler = 'mingw'
        Write-Status "[INFO] Compilador detectado: MinGW (g++)" -Type Info
    }
    elseif (Get-Command clang++.exe -ErrorAction SilentlyContinue) {
        $Compiler = 'clang'
        Write-Status "[INFO] Compilador detectado: Clang (clang++)" -Type Info
    }
    else {
        Write-Status "[ERRO] Nenhum compilador C++ encontrado no PATH!" -Type Error
        Write-Status "       Instale: Visual Studio, MinGW ou Clang" -Type Warning
        exit 1
    }
}

function Build-Project {
    Write-Host ""
    Write-Host "╔════════════════════════════════════════════════════╗" -ForegroundColor Green
    Write-Host "║ Compilando: $ProjectName (C++17)                  ║" -ForegroundColor Green
    Write-Host "╚════════════════════════════════════════════════════╝" -ForegroundColor Green
    Write-Host ""

    # Cria diretórios
    if (-not (Test-Path $BuildDir)) {
        New-Item -ItemType Directory -Path $BuildDir | Out-Null
    }
    if (-not (Test-Path $BinDir)) {
        New-Item -ItemType Directory -Path $BinDir | Out-Null
    }

    # Encontra arquivos fonte
    $Sources = @(Get-ChildItem -Path "$SourceDir\*.cpp" -ErrorAction SilentlyContinue)
    
    if ($Sources.Count -eq 0) {
        Write-Status "[ERRO] Nenhum arquivo .cpp encontrado em $SourceDir" -Type Error
        return $false
    }

    Write-Status "Arquivos encontrados: $($Sources.Count)" -Type Info
    foreach ($Source in $Sources) {
        Write-Host "  - $($Source.Name)"
    }

    $SourceFiles = ($Sources | ForEach-Object { $_.FullName }) -join ' '
    $OutputExe = Join-Path $BinDir "$ProjectName.exe"

    Write-Host ""
    Write-Status "Compilando com: $Compiler" -Type Info
    Write-Host ""

    switch ($Compiler) {
        'msvc' {
            # MSVC
            $IncludeOption = "/I$IncludeDir"
            $OutputOption = "/Fe$OutputExe"
            $WarningLevel = "/W4"
            $OptimizeOption = "/O2"
            
            & cl.exe /std:$CppStandard $WarningLevel $OptimizeOption $IncludeOption $OutputOption $SourceFiles
        }
        'mingw' {
            # MinGW / G++
            $IncludeOption = "-I$IncludeDir"
            $OutputOption = "-o $OutputExe"
            $WarningFlags = "-Wall -Wextra"
            $OptimizeOption = "-$OptimizationLevel"
            
            & g++ -std=$CppStandard $WarningFlags $OptimizeOption $IncludeOption $SourceFiles $OutputOption
        }
        'clang' {
            # Clang
            $IncludeOption = "-I$IncludeDir"
            $OutputOption = "-o $OutputExe"
            $WarningFlags = "-Wall -Wextra"
            $OptimizeOption = "-$OptimizationLevel"
            
            & clang++ -std=$CppStandard $WarningFlags $OptimizeOption $IncludeOption $SourceFiles $OutputOption
        }
    }

    if ($LASTEXITCODE -ne 0) {
        Write-Status "[ERRO] Compilação falhou!" -Type Error
        return $false
    }
    
    Write-Host ""
    Write-Status "✅ Build completo!" -Type Success
    Write-Status "Executável: $OutputExe" -Type Info
    return $true
}

function Run-Project {
    $OutputExe = Join-Path $BinDir "$ProjectName.exe"
    
    if (-not (Test-Path $OutputExe)) {
        Write-Status "Executável não encontrado, compilando..." -Type Warning
        if (-not (Build-Project)) {
            return
        }
    }

    Write-Host ""
    Write-Status "🚀 Executando: $OutputExe" -Type Info
    Write-Host ""
    & $OutputExe
}

function Clean-Project {
    Write-Host ""
    Write-Status "🧹 Limpando arquivos compilados..." -Type Warning
    
    if (Test-Path $BuildDir) {
        Remove-Item -Path $BuildDir -Recurse -Force | Out-Null
    }
    if (Test-Path $BinDir) {
        Remove-Item -Path $BinDir -Recurse -Force | Out-Null
    }
    
    Write-Status "✅ Limpeza concluída" -Type Success
}

function Rebuild-Project {
    Clean-Project
    Build-Project
}

function Show-Help {
    Write-Host ""
    Write-Host "╔════════════════════════════════════════════════════╗" -ForegroundColor Cyan
    Write-Host "║   Data Processor - Build Script PowerShell         ║" -ForegroundColor Cyan
    Write-Host "╚════════════════════════════════════════════════════╝" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "COMANDOS:" -ForegroundColor Green
    Write-Host "  PS> .\build.ps1 -Action build   Compila o projeto" -ForegroundColor White
    Write-Host "  PS> .\build.ps1 -Action run     Compila e executa" -ForegroundColor White
    Write-Host "  PS> .\build.ps1 -Action clean   Remove binários" -ForegroundColor White
    Write-Host "  PS> .\build.ps1 -Action rebuild Limpa e recompila" -ForegroundColor White
    Write-Host "  PS> .\build.ps1 -Action help    Mostra esta mensagem" -ForegroundColor White
    Write-Host ""
    Write-Host "COMPILADORES:" -ForegroundColor Green
    Write-Host "  PS> .\build.ps1 -Compiler msvc   Força MSVC" -ForegroundColor White
    Write-Host "  PS> .\build.ps1 -Compiler mingw  Força MinGW" -ForegroundColor White
    Write-Host "  PS> .\build.ps1 -Compiler clang  Força Clang" -ForegroundColor White
    Write-Host "  PS> .\build.ps1 -Compiler auto   Auto-detecta (padrão)" -ForegroundColor White
    Write-Host ""
    Write-Host "EXEMPLOS:" -ForegroundColor Green
    Write-Host "  PS> .\build.ps1" -ForegroundColor Yellow
    Write-Host "  PS> .\build.ps1 -Action run" -ForegroundColor Yellow
    Write-Host "  PS> .\build.ps1 -Action rebuild -Compiler mingw" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "NOTA: Se receber erro de execução, execute:" -ForegroundColor Yellow
    Write-Host "  PS> Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser" -ForegroundColor Cyan
    Write-Host ""
}

# Main
switch ($Action) {
    'build' {
        Build-Project | Out-Null
    }
    'run' {
        Run-Project
    }
    'clean' {
        Clean-Project
    }
    'rebuild' {
        Rebuild-Project | Out-Null
    }
    'help' {
        Show-Help
    }
    default {
        Show-Help
    }
}
