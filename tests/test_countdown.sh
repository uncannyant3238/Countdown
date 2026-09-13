#!/bin/bash
set -e

if [ "$(id -u)" -ne 0 ]; then
    echo "Error: This script requires root/sudo privileges!" >&2
    exit 1
fi

if [ -f /etc/os-release ]; then
    . /etc/os-release
    case $ID in
        debian|ubuntu|linuxmint)
            apt install automake gcc make
            ;;
        rhel|centos|fedora|rocky|almalinux)
            yum install automake gcc make
            ;;
        *)
            if [[ $ID_LIKE == *"debian"* ]]; then
		echo "Don't know. But It looks like Debian"
               	apt install auto gcc make
            elif [[ $ID_LIKE == *"rhel"* || $ID_LIKE == *"fedora"* ]]; then
                echo "Don't know. But It looks like RHEL."
		yum install automake gcc make
            else
                echo "Don't know. Stop."
		exit
            fi
            ;;
    esac
else
    echo "Don't know. Stop."
    exit
fi

cd ..
./configure
make
read -p "Do you want to install? [Y/n] " input
input=${input:-Y}
if [[ $input =~ ^[Yy]$ ]]; then
    make install
fi

