$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH

Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force -Path "build\obj" | Out-Null

$gpp = "C:\msys64\ucrt64\bin\g++.exe"
$inc = @("-Iinclude", "-Ithird_party/imgui", "-Ithird_party/imgui/backends")

$imguiSources = @(
    "third_party/imgui/imgui.cpp",
    "third_party/imgui/imgui_draw.cpp",
    "third_party/imgui/imgui_tables.cpp",
    "third_party/imgui/imgui_widgets.cpp",
    "third_party/imgui/backends/imgui_impl_glfw.cpp",
    "third_party/imgui/backends/imgui_impl_opengl3.cpp"
)

$imguiObjs = @()
foreach ($src in $imguiSources) {
    $name = [System.IO.Path]::GetFileNameWithoutExtension($src)
    $obj = "build/obj/$name.o"
    $imguiObjs += $obj
    if (-not (Test-Path $obj)) {
        & $gpp -std=c++17 -O2 -w @inc -c $src -o $obj
        if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    }
}

$appSources = @(
    "src/gui_main.cpp",
    "src/services/CatalogSort.cpp",
    "src/services/FileIO.cpp",
    "src/services/LibraryEngine.cpp",
    "src/services/Validation.cpp",
    "src/structures/BookBST.cpp",
    "src/structures/BookList.cpp",
    "src/structures/BorrowList.cpp",
    "src/structures/ReservationQueue.cpp",
    "src/structures/ReturnStack.cpp",
    "src/structures/StudentList.cpp"
)

& $gpp -std=c++17 -O2 -Wall -Wextra @inc @appSources @imguiObjs `
    -lglfw3 -lopengl32 -lgdi32 -mwindows `
    -o build/library_gui.exe

if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

foreach ($dll in @("glfw3.dll", "libgcc_s_seh-1.dll", "libstdc++-6.dll", "libwinpthread-1.dll")) {
    Copy-Item "C:\msys64\ucrt64\bin\$dll" -Destination "build" -Force
}

Write-Output "Built build/library_gui.exe successfully."
