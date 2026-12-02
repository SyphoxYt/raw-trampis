param(
    [Parameter(Mandatory = $true)]
    [string]$ExpectedVersion
)

$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot

function Read-ReleaseText([string]$RelativePath) {
    $path = Join-Path $root $RelativePath
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
        throw "Required release file is missing: $RelativePath"
    }
    return [System.IO.File]::ReadAllText($path, [System.Text.Encoding]::UTF8)
}

function Read-ZipEntryText($Archive, [string]$Name) {
    $entry = $Archive.GetEntry($Name)
    if (-not $entry) { throw "Package is missing $Name" }
    $stream = $entry.Open()
    try {
        $reader = [System.IO.StreamReader]::new($stream, [System.Text.Encoding]::UTF8, $true)
        try { return $reader.ReadToEnd() }
        finally { $reader.Dispose() }
    }
    finally { $stream.Dispose() }
}

$metadata = Read-ReleaseText 'mod.json' | ConvertFrom-Json
if ($metadata.version -cne $ExpectedVersion) {
    throw "mod.json version is '$($metadata.version)', expected '$ExpectedVersion'."
}
$header = "# RawTrampis Pro $ExpectedVersion"
foreach ($file in @('README.md', 'about.md')) {
    $firstLine = ((Read-ReleaseText $file) -split "`r?`n", 2)[0].TrimStart([char]0xFEFF)
    if ($firstLine -cne $header) { throw "$file first heading must be exactly '$header'." }
}

$changelog = Read-ReleaseText 'changelog.md'
$changelogPattern = '(?m)^##\s+' + [regex]::Escape($ExpectedVersion) + '(?=\s|$)'
if ($changelog -notmatch $changelogPattern) { throw "changelog.md has no $ExpectedVersion release section." }
if (-not $metadata.description.Contains($ExpectedVersion)) {
    throw "mod.json description does not mention $ExpectedVersion."
}

$releaseNotesPath = "release_notes_$ExpectedVersion.md"
$releaseNotes = Read-ReleaseText $releaseNotesPath
$releaseHeader = ($releaseNotes -split "`r?`n", 2)[0].TrimStart([char]0xFEFF)
if ($releaseHeader -cne $header) { throw "$releaseNotesPath first heading must be exactly '$header'." }

$packagePath = Join-Path $root 'rawtrampis.mod.geode'
if (-not (Test-Path -LiteralPath $packagePath -PathType Leaf)) { throw 'rawtrampis.mod.geode is missing; run build.ps1.' }
$buildDllPath = Join-Path $root 'build\rawtrampis.mod.dll'
if (-not (Test-Path -LiteralPath $buildDllPath -PathType Leaf)) { throw 'The local build DLL is missing; run build.ps1.' }

Add-Type -AssemblyName System.IO.Compression.FileSystem
$archive = [System.IO.Compression.ZipFile]::OpenRead($packagePath)
try {
    $packageMetadata = Read-ZipEntryText $archive 'mod.json' | ConvertFrom-Json
    if ($packageMetadata.version -cne $ExpectedVersion) {
        throw "Package version is '$($packageMetadata.version)', expected '$ExpectedVersion'."
    }
    if ($packageMetadata.description -cne $metadata.description) {
        throw 'Package description does not match mod.json.'
    }

    $packageDll = $archive.GetEntry('rawtrampis.mod.dll')
    if (-not $packageDll) { throw 'Package is missing rawtrampis.mod.dll.' }
    $packageStream = $packageDll.Open()
    $builtStream = [System.IO.File]::OpenRead($buildDllPath)
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        $packageHash = [BitConverter]::ToString($sha.ComputeHash($packageStream)).Replace('-', '')
        $builtHash = [BitConverter]::ToString($sha.ComputeHash($builtStream)).Replace('-', '')
        if ($packageHash -cne $builtHash) {
            throw 'The package DLL does not match build\rawtrampis.mod.dll. Run build.ps1 before publishing.'
        }
    }
    finally {
        $sha.Dispose()
        $packageStream.Dispose()
        $builtStream.Dispose()
    }
}
finally {
    $archive.Dispose()
}

Write-Host "Release files and package all match $ExpectedVersion."
