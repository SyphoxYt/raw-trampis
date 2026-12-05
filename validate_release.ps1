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
if (@($metadata.tags).Count -lt 1 -or @($metadata.tags).Count -gt 4) {
    throw 'Geode metadata should use one to four focused tags.'
}
$numericVersion = $ExpectedVersion.TrimStart('v')
$projectFile = Read-ReleaseText 'CMakeLists.txt'
if ($projectFile -notmatch ('(?m)^project\(RawTrampis VERSION\s+' + [regex]::Escape($numericVersion) + '\s+LANGUAGES CXX\)')) {
    throw "CMakeLists.txt project version does not match $ExpectedVersion."
}
$lifeProjectFile = Read-ReleaseText 'life-ui/CMakeLists.txt'
if ($lifeProjectFile -notmatch ('(?m)^project\(RawTrampisLife VERSION\s+' + [regex]::Escape($numericVersion) + '\s+LANGUAGES CXX\)')) {
    throw "life-ui/CMakeLists.txt project version does not match $ExpectedVersion."
}
foreach ($dependency in $metadata.dependencies.PSObject.Properties) {
    $dependencyVersion = if ($dependency.Value -is [string]) { $dependency.Value } else { $dependency.Value.version }
    if ($dependencyVersion -notmatch '^(\*|>=v?\d+\.\d+\.\d+(-[A-Za-z0-9.-]+)?)$') {
        throw "Dependency '$($dependency.Name)' has unsupported version constraint '$dependencyVersion'. Geode accepts a wildcard or a single >= version here."
    }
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
if ($metadata.description.Length -gt 45) {
    throw 'Geode-facing description must be 45 characters or fewer.'
}
if ($metadata.links.homepage -cne 'https://rawtrampis.pages.dev') {
    throw 'mod.json homepage link does not match the RawTrampis website.'
}
if ($metadata.issues.info -notmatch '@tramp1s') {
    throw 'mod.json must tell users how to report bugs.'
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

    foreach ($notice in @(
        'resources/rawtrampis.mod/EPL-2.0.txt',
        'resources/rawtrampis.mod/GPL-3.0.txt',
        'resources/rawtrampis.mod/LGPL-3.0.txt',
        'resources/rawtrampis.mod/MIT-SimplePatchLoader.txt',
        'resources/rawtrampis.mod/Qt-6.8.3-NOTICE.txt'
    )) {
        if (-not $archive.GetEntry($notice)) {
            throw "Package is missing third-party license notice $notice."
        }
    }

    $packageLife = $archive.GetEntry('resources/rawtrampis.mod/RawTrampisLife.zip')
    if (-not $packageLife) { throw 'Package is missing resources/rawtrampis.mod/RawTrampisLife.zip.' }
    $packageLifeStream = $packageLife.Open()
    $sourceLifeStream = [System.IO.File]::OpenRead((Join-Path $root 'resources/RawTrampisLife.zip'))
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        $packageLifeHash = [BitConverter]::ToString($sha.ComputeHash($packageLifeStream)).Replace('-', '')
        $sourceLifeHash = [BitConverter]::ToString($sha.ComputeHash($sourceLifeStream)).Replace('-', '')
        if ($packageLifeHash -cne $sourceLifeHash) {
            throw 'The packaged RAWTRAMPIS LIFE bundle does not match resources/RawTrampisLife.zip.'
        }
    }
    finally {
        $sha.Dispose()
        $packageLifeStream.Dispose()
        $sourceLifeStream.Dispose()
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
