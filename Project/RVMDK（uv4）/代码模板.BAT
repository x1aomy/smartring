SET PATH=D:\ARM\ARMCC\Bin;C:\Program Files (x86)\Common Files\Oracle\Java\javapath;C:\Windows\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0\;C:\Windows\System32\OpenSSH\;C:\Program Files (x86)\NVIDIA Corporation\PhysX\Common;C:\Program Files\NVIDIA Corporation\NVIDIA NvDLISR;C:\Program Files\dotnet\;C:\Program Files\MySQL\MySQL Server 8.0\bin\bin;C:\Program Files\MySQL\MySQL Server 8.0\bin;C:\Program Files\Java\jdk1.8.0_202\bin;C:\apache-maven-3.6.3\bin;D:\Git\cmd;C:\Users\Lenovo\AppData\Local\Microsoft\WindowsApps;C:\Program Files\JetBrains\IntelliJ IDEA 2024.1.3\bin;;D:\笔杆论文检测报告\Microsoft VS Code\bin;C:\Users\Lenovo\AppData\Local\GitHubCopilotCLI\;D:\笔杆论文检测报告\Microsoft VS Code\bin\copilot-shim;C:\msys64\ucrt64\bin;
SET ARMCC5_ASMOPT=--diag_suppress=9931
SET ARMCC5_CCOPT=--diag_suppress=9931
SET ARMCC5_LINKOPT=--diag_suppress=9931
SET CPU_TYPE=STM32F103ZE
SET CPU_VENDOR=STMicroelectronics
SET UV2_TARGET=代码模板
SET CPU_CLOCK=0x00B71B00
"D:\ARM\ARMCC\Bin\ArmAsm" --Via "..\..\startup_stm32f10x_hd._ia"
"D:\ARM\ARMCC\Bin\ArmCC" --Via "..\..\core_cm3.__i"
"D:\ARM\ARMCC\Bin\ArmCC" --Via "..\..\system_stm32f10x.__i"
"D:\ARM\ARMCC\Bin\ArmCC" --Via "..\..\misc.__i"
"D:\ARM\ARMCC\Bin\ArmCC" --Via "..\..\stm32f10x_gpio.__i"
"D:\ARM\ARMCC\Bin\ArmCC" --Via "..\..\stm32f10x_rcc.__i"
"D:\ARM\ARMCC\Bin\ArmCC" --Via "..\..\main.__i"
"D:\ARM\ARMCC\Bin\ArmLink" --Via "..\..\iSO-STM32.lnp"
"D:\ARM\ARMCC\Bin\fromelf.exe" "..\..\iSO-STM32.axf" --i32combined --output "..\..\iSO-STM32.hex"
