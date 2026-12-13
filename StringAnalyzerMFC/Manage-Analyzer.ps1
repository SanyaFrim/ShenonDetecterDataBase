[CmdletBinding()]
param(
 [Parameter(Mandatory)][ValidateSet('Create','SetRole')][string]$Action,
 [Parameter(Mandatory)][ValidatePattern('^[a-zA-Z][a-zA-Z0-9_]{0,21}$')][string]$Login,
 [Parameter(Mandatory)][ValidateSet('admin','user')][string]$Role,
 [string]$Database='localhost:C:\database\DATABASE.FDB'
)
$ErrorActionPreference='Stop'
$Login=$Login.ToLowerInvariant()
$Role=$Role.ToLowerInvariant()
$name='ANALYZER_'+$Login.ToUpperInvariant()
$newRole='APP_'+$Role.ToUpperInvariant()
$oldRole=if($Role -eq 'admin'){'APP_USER'}else{'APP_ADMIN'}
$path=Join-Path $env:LOCALAPPDATA "StringAnalyzerMFC\$name.xml"
$admin=Get-Credential -UserName SYSDBA -Message 'Database administrator'
if(!$admin){throw 'Cancelled'}
$builder=[System.Data.Odbc.OdbcConnectionStringBuilder]::new()
$builder.Driver='Firebird/InterBase(r) driver'
$builder['DBNAME']=$Database
$builder['UID']=$admin.UserName
$builder['PWD']=$admin.GetNetworkCredential().Password
$db=[System.Data.Odbc.OdbcConnection]::new($builder.ConnectionString)
try{
 $db.Open()
 $tx=$db.BeginTransaction()
 $cmd=$db.CreateCommand()
 $cmd.Transaction=$tx
 function Invoke-Statement([string]$sql){
    $cmd.CommandText=$sql
    [void]$cmd.ExecuteNonQuery()
 }
 $cmd.CommandText="SELECT ROLE FROM USERS WHERE FB_USERNAME='$name'"
 $current=$cmd.ExecuteScalar()
 if($Action -eq 'Create'){
    if($current -or (Test-Path $path)){throw 'Account or password file already exists'}
    $bytes=[byte[]]::new(21)
    [Security.Cryptography.RandomNumberGenerator]::Create().GetBytes($bytes)
    $pw=[Convert]::ToBase64String($bytes)+'z9A'
    $credential=[pscredential]::new($name,(ConvertTo-SecureString $pw -AsPlainText -Force))
    [void][IO.Directory]::CreateDirectory((Split-Path $path))
    $credential | Export-Clixml -Path $path -NoClobber
    Invoke-Statement "CREATE USER $name PASSWORD '$pw'"
    Invoke-Statement "INSERT INTO USERS(LOGIN,ROLE,FB_USERNAME,PASSWORD_HASH) VALUES ('$Login','$Role','$name',UUID_TO_CHAR(GEN_UUID()))"
 }else{
    if(!$current){throw 'Unknown profile'}
    if($current -eq $Role){throw 'Role already assigned'}
    $cmd.CommandText="SELECT COUNT(*) FROM USERS WHERE ROLE='admin' AND FB_USERNAME IS NOT NULL"
    if($Role -eq 'user' -and [int]$cmd.ExecuteScalar() -lt 2){throw 'Cannot demote last administrator'}
    Invoke-Statement "REVOKE $oldRole FROM USER $name"
    Invoke-Statement "UPDATE USERS SET ROLE='$Role' WHERE FB_USERNAME='$name'"
 }
 Invoke-Statement "GRANT $newRole TO USER $name"
 $tx.Commit()
 Write-Output "$name -> $newRole"
 if($Action -eq 'Create'){Write-Output $path}
}finally{
 if($tx){$tx.Dispose()}
 $db.Dispose()
}
