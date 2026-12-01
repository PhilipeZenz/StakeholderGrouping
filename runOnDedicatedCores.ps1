# Helper script for performance tests on windows to start
# the StakeholderGrouping.exe on two dedicated cpu cores.

$stakeholderGroupingExecutable = Join-Path -Path $PSScriptRoot -ChildPath "StakeholderGrouping.exe"

$numDedicatedCores = 2

# Calculate bit masks
$numTotalCores = (Get-CimInstance Win32_ComputerSystem).NumberOfLogicalProcessors
if ($numTotalCores -le $numDedicatedCores) {
	Write-Error "To few ($numTotalCores) available!"
	exit
}

[Int64]$allCoresInt = (1L -shl $numTotalCores) - 1
[Int64]$otherCoresInt = (1L -shl ($numTotalCores - $numDedicatedCores)) - 1
[Int64]$testCoresInt = $allCoresInt - $otherCoresInt

$allCoresMask = [IntPtr]$allCoresInt
$otherCoresMask = [IntPtr]$otherCoresInt
$testCoresMask = [IntPtr]$testCoresInt


Write-Host "Starting StakeholderGrouping.exe on the $numDedicatedCores last cores ..."
$stakeholderGroupingProcess = Start-Process -FilePath $stakeholderGroupingExecutable -PassThru
$stakeholderGroupingProcess.PriorityClass = "High"
$stakeholderGroupingProcess.ProcessorAffinity = $testCoresMask
$TestPID = $stakeholderGroupingProcess.Id

Write-Host "Start process watcher do keep dedicated cores free of work ..."
$watcherJob = Start-Job -ScriptBlock {
	param($otherCoresInt, $protectedPID)
	$otherCoresMask = [IntPtr]$otherCoresInt
    
	while ($true) {
		Get-Process | ForEach-Object {
			if ($_.Id -ne $protectedPID) {
				try {
					if ($_.ProcessorAffinity -ne $null -and $_.ProcessorAffinity -ne $otherCoresMask) {
						$_.ProcessorAffinity = $otherCoresMask
					}
				}
				catch {}
			}
		}
		Start-Sleep -Milliseconds 500
	}
} -ArgumentList $otherCoresMask.ToInt64(), $TestPID

try {
	$stakeholderGroupingProcess.WaitForExit()
}
finally {
	Write-Host "Making all cores available again ..."
	if ($watcherJob) {
		Stop-Job -Job $watcherJob -ErrorAction SilentlyContinue
		Remove-Job -Job $watcherJob -ErrorAction SilentlyContinue
	}
	Get-Process | ForEach-Object {
		try {
			if ($_.ProcessorAffinity -ne $null) {
				$_.ProcessorAffinity = $allCoresMask
			}
		}
		catch {}
	}
	Write-Host "Made all cores available again!"
}
