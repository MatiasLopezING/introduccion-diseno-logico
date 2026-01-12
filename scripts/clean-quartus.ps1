param(
  [string]$Root = (Resolve-Path "..").Path
)

$foldersToRemove = @(
  "db",
  "incremental_db",
  "greybox_tmp",
  "output_files",
  "simulation"
)

Write-Host "Cleaning Quartus generated folders under: $Root"

Get-ChildItem -Path $Root -Recurse -Directory -Force |
  Where-Object { $foldersToRemove -contains $_.Name } |
  ForEach-Object {
    Write-Host "Removing $($_.FullName)"
    Remove-Item -LiteralPath $_.FullName -Recurse -Force -ErrorAction SilentlyContinue
  }

Write-Host "Done. (This does not touch source/design files.)"
