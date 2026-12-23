Get-Content CMakeLists.txt -Raw | Select-String -Pattern "(?s)project.+?VERSION (\d+\.\d+\.\d+)" -List | %{ "$( $_.Matches.Groups[1] )" } | Write-Output
