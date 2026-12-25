---
layout: assignment
permalink: Projects/BootingCustomKernel
title: "CS376: Operating Systems - Booting a Custom Linux Kernel"

info:
  coursenum: CS376
  purpose: "Build, install and boot your own Linux kernel in a virtual machine, add a boot message to it, and debug it with gdb. The kernel is the privileged program everything else runs on."
  points: 100
  goals:
    - To use qemu to boot a virtualized operating system
    - To build and install a custom Linux kernel
    - To manipulate the source code of the Linux kernel

  rubric:
    - weight: 14
      description: 'Patch file: single diff or git diff of your real changes'
      preemerging: "No patch file is submitted."
      beginning: "A patch exists, but it fails to apply or is missing part of the change."
      progressing: "The patch applies, but it also holds unrelated changes or many 'Only in' lines."
      proficient: "One patch file made with diff -ruB against pristine_linux (or git diff between your commits) applies cleanly to the pristine tree and contains only your real source changes."
    - weight: 16
      description: "The printme kernel parameter in init/main.c"
      preemerging: "The parameter is not added."
      beginning: "A variable is added, but it is not connected to the command line."
      progressing: "The parameter is parsed, but it is set in a different way from reset_devices or stays set without the argument."
      proficient: "A printme parameter is declared and parsed from the kernel command line the same way as reset_devices, and it is 1 only when printme is passed."
    - weight: 16
      description: "printk after calibrate_delay() in start_kernel()"
      preemerging: "No printk is added."
      beginning: "A printk exists, but it prints every boot or never prints."
      progressing: "The message prints when printme is set, but it is in a different spot or the wording differs slightly."
      proficient: "The code after calibrate_delay() in start_kernel() prints exactly \"Hello World from Me!\\n\" with printk when printme is 1, and only then."
    - weight: 8
      description: "Kernel built with EXTRAVERSION .19-LASTNAME"
      preemerging: "No custom kernel is built."
      beginning: "A build is attempted but never installed or booted."
      progressing: "The kernel builds and installs, but the EXTRAVERSION is wrong."
      proficient: "The kernel is built with make -j2 EXTRAVERSION='.19-LASTNAME', installed with make install and update-grub, and uname -r shows your last name."
    - weight: 14
      description: "Verification with and without printme (dmesg evidence)"
      preemerging: "No verification is given."
      beginning: "The result is described, but no output is shown."
      progressing: "Evidence is given for the printme boot, but not for the normal boot."
      proficient: "The README shows dmesg | grep -i \"Hello World from Me\" printing the message on a boot with printme, and printing nothing on a normal boot."
    - weight: 4
      description: "Kernel boots normally without the parameter"
      preemerging: "The custom kernel does not boot."
      beginning: "The kernel boots only after a manual workaround."
      progressing: "The kernel boots, but with errors you do not mention."
      proficient: "The custom kernel boots to a login prompt without printme and is the one used in the dmesg evidence."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the patch file or the README missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (the single patch file and the README, as the page directs, and not the whole kernel tree or the disk image); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that lists the steps you ran, the dmesg evidence with and without printme, and any problems and how you fixed them, plus clear comments on the lines you added to main.c. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the patch file and the README with dmesg evidence.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the patch is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "The patch changes only init/main.c in the kernel tree, in one hunk per change, with the README beside it; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (the printme parameter, the exact Hello World from Me! message, and a patch file with a descriptive name such as printme.patch), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (the printme parameter, the exact Hello World from Me! message, and a patch file with a descriptive name such as printme.patch); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."

  readings:
    - rlink: https://elixir.bootlin.com/linux/v2.6.22.19/source
      rtitle: The Linux Source Code
    - rlink: https://launchpad.net/linux/2.6.22/2.6.22.19
      rtitle: "Linux Version 2.6.22.19 Download Page"
    - rlink: https://kernelnewbies.org/
      rtitle: "Kernelnewbies - a Community of Aspiring Linux Kernel Developers"
    - rlink: https://makelinux.github.io/kernel/map/
      rtitle: "Interactive Map of Linux Kernel Functions"
    - rlink: https://tldp.org/
      rtitle: "The Linux Documentation Project"

tags:
  - linux
  - kernel
  - project

---

> **Core Concepts.** The kernel is a privileged program that runs at boot and manages the machine. Everything else this semester runs on top of the kernel you build here, so the compile, install and boot cycle pays off in every later kernel project. Once you can boot your own kernel, the [debugging section](#debugging-the-kernel-with-qemu-and-gdb) shows how to set breakpoints inside it with gdb.

## What to Do

You set up a virtual machine, build and boot a custom Linux kernel, add a small change that prints a message at boot, and turn your change into a patch. Work alone. Plan on six to eight hours, plus build time. The kernel is version [2.6.22.19](https://launchpad.net/linux/2.6.22/2.6.22.19), which is old but fine for studying the algorithms and structures that are still evolving today.

This project sequence was inspired by SIGCSE 2010, Dr. Michael Haungs of California Polytechnic State University, Robert Hess of Oregon State University and Carolyna Ayala of Algonquin College. Thanks also to Gaylord Holder and Keith Horrocks of Drexel University for automating the virtual machine and updating these directions.

### Step 1: Install QEMU

Install QEMU on your computer by following [the instructions for your system](https://www.qemu.org/download/). Windows users can use [a pre-built binary](https://qemu.weilnetz.de/w64/), and may want to add the install folder (likely `C:\Program Files\qemu`) to their path using [these instructions](https://www.c-sharpcorner.com/article/how-to-addedit-path-environment-variable-in-windows-11/). A build with a hypervisor such as [kvm](https://www.tecmint.com/install-qemu-kvm-ubuntu-create-virtual-machines/) runs faster.

### Step 2: Download the Disk Image

The image has Debian Linux with the tools you need and the kernel source in the `user` home folder. If you do not have it, download all six parts, then extract the `001` file with a zip program, or join the parts into `base.zip` with `cat base.zip.00? > base.zip` and extract it. That gives you `base.qcow2`.

- [base.zip.001](../files/proj-booting/base.zip.001)
- [base.zip.002](../files/proj-booting/base.zip.002)
- [base.zip.003](../files/proj-booting/base.zip.003)
- [base.zip.004](../files/proj-booting/base.zip.004)
- [base.zip.005](../files/proj-booting/base.zip.005)
- [base.zip.006](../files/proj-booting/base.zip.006)

On Linux or macOS, one line does it all:

```
for i in {1..6}; do wget "https://www.billmongan.com/Ursinus-CS376/files/proj-booting/base.zip.00$i"; done; cat base.zip.00{1..6} >base.zip; unzip base.zip
```

### Step 3: Make Your Own Disk Image

Work on a snapshot so you can start over without downloading again. It is a small second image that stores only your changes:

`qemu-img create -f qcow2 -b base.qcow2 -F qcow2 local.qcow2`

Use the full path to `base.qcow2` if it is elsewhere, for example `/opt/kernelproj/base.qcow2`.

### Step 4: Boot the Image

`qemu-system-x86_64 -display curses -drive file=local.qcow2 -m 1024M -smp 8 -accel tcg`

- `qemu-system-x86_64` runs a 64-bit virtual machine. If you have `kvm`, use `kvm` instead wherever this appears. It is much faster, so try it.
- `-display curses` boots in text mode instead of a window. It is optional.
- `-drive file=local.qcow2` is your disk, linked to `base.qcow2`.
- `-m 1024M -smp 8 -accel tcg` set the memory, the number of CPU cores and the accelerator. They are optional.

### Step 5: Log In

Log in as `user` with password `user`, or as `root` with password `root`. Change both passwords with `passwd` to ones you will remember.

To quit, become root (`su`, then the root password) and type `halt`. To get back to your own shell, press `Alt-2` and type `quit` at the qemu prompt.

### Step 6: Build Your Kernel

The `user` home folder has `linux-2.6.22.19` and `pristine_linux`. They are two copies of the source, so you have a backup of the original. Working in the virtual machine is slow. If you use `kvm` and Linux, you can instead build on your own computer and boot the result. That is Step 6b. Otherwise, start here.

First, reset the settings and download my configuration and Makefile. Normally you would pick options with `make menuconfig`. I chose them for you, to build a minimal kernel with no extra drivers and no stack protection, which speeds up the build:

```
cd linux-2.6.22.19
make clean; make mrproper; make clean
wget --no-check-certificate www.billmongan.com/Ursinus-CS376/files/proj-booting/config-2.6.22.19-debian -O .config
wget --no-check-certificate www.billmongan.com/Ursinus-CS376/files/proj-booting/Makefile -O Makefile
make oldconfig
```

Then build. Replace `LASTNAME` with your last name, with no spaces. Your kernel then shows up with your name in the boot menu. The `-j2` flag uses two jobs, and `C=0` skips extra source checks. This makes `arch/x86_64/boot/bzImage`:

```
make -j2 EXTRAVERSION='.19-LASTNAME' C=0
```

After any change, run this build again. You do not need to repeat the configuration step.

**Step 6b (optional): build outside the virtual machine.** This is faster, and works only on Linux. Install the packages and settings:

```
sudo apt install qemu-system qemu-kvm virt-manager virtinst libvirt-clients bridge-utils libvirt-daemon-system build-essential gcc gdb valgrind vim git unzip
sudo systemctl enable --now libvirtd
sudo systemctl start libvirtd
sudo usermod -aG kvm $USER
sudo usermod -aG libvirt $USER
```

Fork [the kernel repository](https://github.com/BillJr99/linux-2.6.22.19) on GitHub, make sure your ssh key is on GitHub, and clone your fork:

```
git clone git@github.com:<your git username>/linux-2.6.22.19.git
```

This kernel needs an old version of `make`. Download [make3.tar.bz2](../files/proj-booting/make3.tar.bz2) and extract it:

```
tar xvjpf make3.tar.bz2
```

Then define an alias, adjusted to wherever you extracted it, and type `make3` wherever these steps say `make`:

```
alias make3="~/home/wmm24/public/make3/bin/make"
```

You can instead [download a 3.x `make`](https://ftp.gnu.org/gnu/make/) and build it yourself.

### Step 7: Install and Boot

**Inside the virtual machine.** Become root and install. GRUB is the boot loader that lists the kernels you can start:

```
su
make install
update-grub
```

Type `exit` to leave root. The prompt changes from `#` to `$`. Then reboot, and in the boot menu choose the kernel with your name:

```
su
reboot
```

**Outside the virtual machine.** Skip the install. Add these parameters to your `qemu` or `kvm` command. You may need `cd ..` first, or different paths, so that the command finds `local.qcow2` and `bzImage`:

```
-kernel linux-2.6.22.19/arch/x86_64/boot/bzImage -append 'root=/dev/hda1 ro'
```

### Step 8: Add a Boot Message

Make a small change. If the new parameter `printme` is given at boot, print `"Hello World from Me!"`.

1. `cd linux-2.6.22.19/init` and open `main.c` with `vim`.
2. Find how `reset_devices` is coded: type `/reset_devices` and press `n` for the next match. It appears in several places. For each one, copy the block and rename it `printme`.
3. After the `calibrate_delay()` call in `start_kernel()`, check whether `printme` is `1`. If so, `printk("Hello World from Me!\n");`.
4. Save, then build and install as in Steps 6 and 7.

To pass the parameter inside the virtual machine, arrow down to your kernel in GRUB and press `e`. Go to the end of the bottom line, add a space and `printme`, and press Control-X. From outside, add `printme` inside the quotes of the `append` parameter. Later, you can just press enter to boot normally.

### Step 9: Check It

Log in and run:

`dmesg | grep -i "Hello World from Me"`

Then reboot without `printme` and run it again. The message should appear only when you pass `printme`.

### Debugging the Kernel with QEMU and gdb

You cannot attach a normal debugger to a kernel, because it is what runs debuggers. But QEMU can act as a remote gdb server. A `printk` tells you that something happened. A breakpoint stops you before it happens, so you can inspect every variable. This is the fastest way to understand a subtle bug in a syscall or scheduler change.

1. Start QEMU frozen. `-s` opens a gdb server on port 1234, and `-S` freezes the CPU until gdb says to continue:

```
qemu-system-x86_64 -drive file=local.qcow2 -m 1024M \
  -kernel linux-2.6.22.19/arch/x86_64/boot/bzImage -append 'root=/dev/hda1 ro' \
  -s -S
```

{:start="2"}
2. In a second terminal, in your kernel folder, start gdb on `vmlinux` (the uncompressed image with symbols, not `bzImage`) and attach:

```
gdb linux-2.6.22.19/vmlinux
(gdb) target remote localhost:1234
```

{:start="3"}
3. Set a breakpoint and run to it:

```
(gdb) break start_kernel        # or your own function, e.g. sys_mysend
(gdb) continue
```

{:start="4"}
4. Look around when it stops:

```
(gdb) next                      # step over one line
(gdb) step                      # step into a call
(gdb) print system_state        # inspect a kernel variable
(gdb) backtrace                 # see the call stack
```

This is the gdb workflow from [GDB and Valgrind](../GDBValgrind), applied to a program that is the whole kernel, reached over a remote connection. [Bochs](https://bochs.sourceforge.io/) and its built-in debugger work too, but QEMU with gdb is the one to use here.

**Common mistakes.** Pointing gdb at `bzImage` instead of `vmlinux`. Forgetting `-S`, so the kernel runs past your breakpoint before gdb attaches. Attaching to an old `vmlinux` after you rebuilt, so the symbols no longer match the image you booted.

### Step 10: Make a Patch

A patch is one file that holds your changes and that others can apply to their own copy.

**Inside the virtual machine.** `pristine_linux` was never built, so object files exist only in your tree, and `diff` reports them with one `Only in` line each. You do not need to `make clean` first. `-r` recurses and `-B` ignores blank-line changes:

```
cd ~
diff -ruB linux-2.6.22.19 pristine_linux >my.patch
```

> **You do not need to `make clean` before diffing.** The `-r` flag makes `diff` recurse the trees, and because `pristine_linux` was never built, any object files (`.o`, `.cmd`, `bzImage`, etc.) exist **only** in your built `linux-2.6.22.19` tree. With `diff -ruB`, files that appear in just one tree are reported with a single `Only in linux-2.6.22.19: ...` line rather than a full binary dump, so they add only a trivial one-liner to your patch and do not bloat it. (The `-B` flag additionally ignores changes that only add or remove blank lines.) Cleaning first does no harm, but it is not necessary - you can generate a usable patch at any time.
>
> If you would still prefer a spotless patch with no `Only in ...` noise at all, you *may* run `make clean` in `linux-2.6.22.19` first, but this is optional:
>
> ```
> cd linux-2.6.22.19 && make clean && cd ..
> diff -ruB linux-2.6.22.19 pristine_linux >my.patch
> ```

To get the patch out of the virtual machine, you can mount the image on a Linux computer with `libguestfs-tools`:

```
sudo apt install libguestfs-tools
sudo chmod 644 /boot/vmlinuz-*
```

Run this from the folder with `local.qcow2`. It mounts the first partition read-only on `mnt`:

```
mkdir mnt
guestmount -r -a local.qcow2 -m /dev/sda1 mnt
```

Then copy the file:

```
cd mnt/home/user
cp my.patch ~
```

If you are on a remote server such as `stratus.ursinus.edu`, copy it to your computer from a local terminal:

```
scp <your user name>@stratus.ursinus.edu:my.patch ~/Desktop
```

Unmount when you finish. This is important:

```
cd ~
umount mnt
```

**Outside the virtual machine, with git.** Commit and push your change:

```
git add init/main.c
git commit -m "Adding a printme boot parameter that prints to the screen"
git pull
git push
```

`git log` lists the commits, each with a hash. Make the patch from the hashes of your first and last real commits. Choose commits close together and recent, so the patch stays small:

`git diff firstcommit lastcommit > my.patch`

<!-- 
References:
Grub boot no graphical splash: https://superuser.com/questions/986875/grub2-is-it-possible-to-disable-graphics-drivers-through-kernel-boot-command
Download kernel: https://launchpad.net/linux/2.6.22/2.6.22.19
Download qemu: https://www.qemu.org/download/
Download QEMU for Windows: https://qemu.weilnetz.de/w64/
Linux Cross Reference: https://elixir.bootlin.com/linux/v2.6.22.19/source
apt-key update: https://www.linuxquestions.org/questions/linux-software-2/unable-to-connect-to-keys-gnupg-net-838576/
update certificates: https://serverfault.com/questions/891734/debian-wheezy-outdated-root-certificates
debugging: https://nickdesaulniers.github.io/blog/2018/10/24/booting-a-custom-linux-kernel-in-qemu-and-debugging-it-with-gdb/
-->

## What to Turn In

Make one Canvas submission. You work on your own.

1. The patch file, named clearly (for example `printme.patch`). It should apply cleanly to the pristine kernel and change only `init/main.c`.
2. A `README` that lists the steps you ran, shows the `dmesg | grep -i "Hello World from Me"` output with and without `printme`, and describes any problems and how you fixed them.
3. Do not submit the kernel tree, the `.qcow2` image, `bzImage` or other build output. The gdb section is practice. The patch and README are what you submit.

## How It Is Graded

The rubric at the bottom of this page has one row for each step above, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Your virtual machine boots and you can log in.
- The boot menu lists a kernel with your name, and you chose it.
- `dmesg` shows the message with `printme` and not without.
- `diff` or `git diff` shows changes only in `init/main.c`.
- Your patch applies cleanly to the pristine tree.
