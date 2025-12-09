# CSV einlesen – eine Zeile, eine Spalte, Semikolon-getrennt
$csv = Import-Csv -Path "date.csv" -Delimiter ';' -Header "Datum"

# Datum parsen (automatisch oder exakt dd.MM.yyyy)
$date = [datetime]::Parse($csv.Datum)

# +1 Tag berechnen
$next = $date.AddDays(1).ToString("dd.MM.yyyy")

# Neue CSV schreiben: Originaldatum ; neues Datum
"$($csv.Datum);$next" | Out-File -FilePath "date.csv" -Encoding UTF8
