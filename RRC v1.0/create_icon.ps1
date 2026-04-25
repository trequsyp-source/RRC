# Generate icon.ico for Rust Recoil Control (One Dark themed)
# Uses .NET System.Drawing - no external dependencies.
Add-Type -AssemblyName System.Drawing

function New-IconBitmap([int]$size) {
    $scale = 4
    $S = $size * $scale
    $bmp = New-Object System.Drawing.Bitmap($S, $S, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $g   = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode     = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
    $g.PixelOffsetMode   = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality

    # One Dark palette
    $bgDark    = [System.Drawing.Color]::FromArgb(255, 30, 33, 42)
    $bgMid     = [System.Drawing.Color]::FromArgb(255, 40, 44, 56)
    $accent    = [System.Drawing.Color]::FromArgb(255, 97, 175, 239)
    $accentDim = [System.Drawing.Color]::FromArgb(120, 97, 175, 239)
    $red       = [System.Drawing.Color]::FromArgb(255, 224, 108, 117)
    $white     = [System.Drawing.Color]::FromArgb(255, 230, 232, 237)

    $cx = [int]($S / 2); $cy = [int]($S / 2)

    # Rounded square background
    $radius = [int]($S * 0.18)
    $d = $radius * 2
    $path = New-Object System.Drawing.Drawing2D.GraphicsPath
    $path.AddArc(0, 0, $d, $d, 180, 90)
    $path.AddArc($S - $d - 1, 0, $d, $d, 270, 90)
    $path.AddArc($S - $d - 1, $S - $d - 1, $d, $d, 0, 90)
    $path.AddArc(0, $S - $d - 1, $d, $d, 90, 90)
    $path.CloseFigure()
    $brushBg = New-Object System.Drawing.SolidBrush($bgDark)
    $g.FillPath($brushBg, $path)
    $brushBg.Dispose(); $path.Dispose()

    # Inner subtle border
    $inset = [int]($S * 0.04)
    $r2 = [int]($radius * 0.85) * 2
    $innerPath = New-Object System.Drawing.Drawing2D.GraphicsPath
    $innerPath.AddArc($inset, $inset, $r2, $r2, 180, 90)
    $innerPath.AddArc($S - $inset - $r2 - 1, $inset, $r2, $r2, 270, 90)
    $innerPath.AddArc($S - $inset - $r2 - 1, $S - $inset - $r2 - 1, $r2, $r2, 0, 90)
    $innerPath.AddArc($inset, $S - $inset - $r2 - 1, $r2, $r2, 90, 90)
    $innerPath.CloseFigure()
    $penInner = New-Object System.Drawing.Pen($bgMid, [math]::Max(2, $S / 100))
    $g.DrawPath($penInner, $innerPath)
    $penInner.Dispose(); $innerPath.Dispose()

    # Outer reticle ring
    $outerR = [int]($S * 0.36)
    $ringW  = [math]::Max(3, $S / 50)
    $penRing = New-Object System.Drawing.Pen($accent, $ringW)
    $g.DrawEllipse($penRing, $cx - $outerR, $cy - $outerR, $outerR * 2, $outerR * 2)
    $penRing.Dispose()

    # Inner dim ring
    $innerR = [int]($S * 0.22)
    $penInnerRing = New-Object System.Drawing.Pen($accentDim, [math]::Max(2, $S / 80))
    $g.DrawEllipse($penInnerRing, $cx - $innerR, $cy - $innerR, $innerR * 2, $innerR * 2)
    $penInnerRing.Dispose()

    # Crosshair ticks
    $tickLen = [int]($S * 0.12)
    $gap     = [int]($S * 0.06)
    $tickW   = [math]::Max(3, $S / 55)
    $penTick = New-Object System.Drawing.Pen($accent, $tickW)
    $penTick.StartCap = [System.Drawing.Drawing2D.LineCap]::Round
    $penTick.EndCap   = [System.Drawing.Drawing2D.LineCap]::Round
    $g.DrawLine($penTick, $cx - $outerR - [int]($tickLen/2), $cy, $cx - $gap, $cy)
    $g.DrawLine($penTick, $cx + $gap, $cy, $cx + $outerR + [int]($tickLen/2), $cy)
    $g.DrawLine($penTick, $cx, $cy - $outerR - [int]($tickLen/2), $cx, $cy - $gap)
    $g.DrawLine($penTick, $cx, $cy + $gap, $cx, $cy + $outerR + [int]($tickLen/2))
    $penTick.Dispose()

    # Center dot (red)
    $dotR = [math]::Max(4, [int]($S * 0.025))
    $brushDot = New-Object System.Drawing.SolidBrush($red)
    $g.FillEllipse($brushDot, $cx - $dotR, $cy - $dotR, $dotR * 2, $dotR * 2)
    $brushDot.Dispose()

    # Recoil vector arrow (top right, pointing down)
    $arrowX    = $cx + [int]($S * 0.32)
    $arrowTopY = $cy - [int]($S * 0.42)
    $arrowBotY = $cy - [int]($S * 0.30)
    $arrowW    = [math]::Max(3, $S / 60)
    $penArrow = New-Object System.Drawing.Pen($white, $arrowW)
    $penArrow.StartCap = [System.Drawing.Drawing2D.LineCap]::Round
    $g.DrawLine($penArrow, $arrowX, $arrowTopY, $arrowX, $arrowBotY)
    $penArrow.Dispose()
    $head = [int]($S * 0.03)
    $brushArrow = New-Object System.Drawing.SolidBrush($white)
    $triangle = @(
        (New-Object System.Drawing.Point(($arrowX - $head), ($arrowBotY - [int]($head/2)))),
        (New-Object System.Drawing.Point(($arrowX + $head), ($arrowBotY - [int]($head/2)))),
        (New-Object System.Drawing.Point($arrowX, ($arrowBotY + $head)))
    )
    $g.FillPolygon($brushArrow, $triangle)
    $brushArrow.Dispose()

    $g.Dispose()

    # Downscale
    $final = New-Object System.Drawing.Bitmap($size, $size, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $fg = [System.Drawing.Graphics]::FromImage($final)
    $fg.SmoothingMode     = [System.Drawing.Drawing2D.SmoothingMode]::HighQuality
    $fg.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
    $fg.PixelOffsetMode   = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
    $fg.DrawImage($bmp, (New-Object System.Drawing.Rectangle(0, 0, $size, $size)))
    $fg.Dispose(); $bmp.Dispose()
    return $final
}

# Save a PNG as encoded bytes for each size, then assemble a multi-image ICO.
function Save-IcoFile([string]$path, [int[]]$sizes) {
    $bitmaps = @()
    $pngBytes = @()
    foreach ($s in $sizes) {
        $bm = New-IconBitmap $s
        $bitmaps += $bm
        $ms = New-Object System.IO.MemoryStream
        $bm.Save($ms, [System.Drawing.Imaging.ImageFormat]::Png)
        $pngBytes += ,$ms.ToArray()
        $ms.Dispose()
    }

    $fs = [System.IO.File]::Open($path, [System.IO.FileMode]::Create)
    $bw = New-Object System.IO.BinaryWriter($fs)
    try {
        # ICONDIR
        $bw.Write([uint16]0)              # reserved
        $bw.Write([uint16]1)              # type = ICO
        $bw.Write([uint16]$sizes.Count)   # count

        # ICONDIRENTRY table
        $offset = 6 + 16 * $sizes.Count
        for ($i = 0; $i -lt $sizes.Count; $i++) {
            $s = $sizes[$i]
            $w = if ($s -ge 256) { 0 } else { $s }
            $h = if ($s -ge 256) { 0 } else { $s }
            $bw.Write([byte]$w)
            $bw.Write([byte]$h)
            $bw.Write([byte]0)                   # colors
            $bw.Write([byte]0)                   # reserved
            $bw.Write([uint16]1)                 # planes
            $bw.Write([uint16]32)                # bitcount
            $bw.Write([uint32]$pngBytes[$i].Length)
            $bw.Write([uint32]$offset)
            $offset += $pngBytes[$i].Length
        }
        # PNG data blocks
        foreach ($b in $pngBytes) { $bw.Write($b) }
    } finally {
        $bw.Dispose(); $fs.Dispose()
        foreach ($bm in $bitmaps) { $bm.Dispose() }
    }
}

$out = Join-Path $PSScriptRoot 'icon.ico'
Save-IcoFile $out @(16, 24, 32, 48, 64, 128, 256)

# Also save a PNG preview
$preview = New-IconBitmap 256
$preview.Save((Join-Path $PSScriptRoot 'icon_preview.png'), [System.Drawing.Imaging.ImageFormat]::Png)
$preview.Dispose()

Write-Host "Icon created: $out"
Write-Host "Preview:      $(Join-Path $PSScriptRoot 'icon_preview.png')"
