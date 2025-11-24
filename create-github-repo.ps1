# PowerShell script to create GitHub repository
Write-Host "=====================================================" -ForegroundColor Cyan
Write-Host "  GitHub Repository Creator for 'aaukat'" -ForegroundColor Cyan
Write-Host "=====================================================" -ForegroundColor Cyan
Write-Host ""

Write-Host "This script will help you create a GitHub repository." -ForegroundColor White
Write-Host ""
Write-Host "Do you have a GitHub Personal Access Token? (y/n)" -ForegroundColor Yellow
$hasToken = Read-Host

if ($hasToken -eq 'y' -or $hasToken -eq 'Y') {
    Write-Host ""
    Write-Host "Enter your GitHub Personal Access Token:" -ForegroundColor Yellow
    Write-Host "(Create one at: https://github.com/settings/tokens with 'repo' scope)" -ForegroundColor Gray
    $token = Read-Host -AsSecureString
    $tokenPlain = [Runtime.InteropServices.Marshal]::PtrToStringAuto([Runtime.InteropServices.Marshal]::SecureStringToBSTR($token))
    
    Write-Host ""
    Write-Host "Creating repository..." -ForegroundColor Yellow
    
    $headers = @{
        "Authorization" = "Bearer $tokenPlain"
        "Accept" = "application/vnd.github.v3+json"
    }
    
    $body = @{
        "name" = "aaukat"
        "description" = "Student Grade Monitoring System - Simple Version (CSC 307)"
        "private" = $false
    } | ConvertTo-Json
    
    try {
        $response = Invoke-RestMethod -Uri "https://api.github.com/user/repos" -Method Post -Headers $headers -Body $body -ContentType "application/json"
        
        Write-Host ""
        Write-Host "✓ Repository created successfully!" -ForegroundColor Green
        Write-Host "Repository URL: $($response.html_url)" -ForegroundColor Cyan
        Write-Host ""
        Write-Host "Pushing code..." -ForegroundColor Yellow
        
        git push -u origin main
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host ""
            Write-Host "✓ Code pushed successfully!" -ForegroundColor Green
            Write-Host "View at: $($response.html_url)" -ForegroundColor Cyan
            Start-Process $response.html_url
        }
    }
    catch {
        Write-Host ""
        Write-Host "✗ Error: $($_.Exception.Message)" -ForegroundColor Red
        Write-Host "Please create the repository manually (see instructions below)" -ForegroundColor Yellow
        $hasToken = 'n'
    }
}

if ($hasToken -ne 'y' -and $hasToken -ne 'Y') {
    Write-Host ""
    Write-Host "=====================================================" -ForegroundColor Yellow
    Write-Host "  Manual Setup Instructions" -ForegroundColor Yellow
    Write-Host "=====================================================" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "1. Go to: https://github.com/new" -ForegroundColor White
    Write-Host "2. Repository name: " -ForegroundColor White -NoNewline
    Write-Host "aaukat" -ForegroundColor Cyan
    Write-Host "3. Description: Student Grade Monitoring System" -ForegroundColor White
    Write-Host "4. Select: Public" -ForegroundColor White
    Write-Host "5. DO NOT check 'Add a README file'" -ForegroundColor Red
    Write-Host "6. Click 'Create repository'" -ForegroundColor White
    Write-Host ""
    Write-Host "7. After creating, run this command:" -ForegroundColor White
    Write-Host "   git push -u origin main" -ForegroundColor Cyan
    Write-Host ""
    
    $open = Read-Host "Open GitHub in browser now? (y/n)"
    if ($open -eq 'y' -or $open -eq 'Y') {
        Start-Process "https://github.com/new"
        Write-Host ""
        Write-Host "✓ Browser opened. After creating the repo, run:" -ForegroundColor Green
        Write-Host "   git push -u origin main" -ForegroundColor Cyan
    }
}

Write-Host ""
