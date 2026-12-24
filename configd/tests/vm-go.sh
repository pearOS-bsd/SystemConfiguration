#!/bin/sh
# runs ON a private pearOS VM with /var/cfgd/{configd,bundles.tar,com.apple.configd.plist (ProgramArguments: run.sh)}: our bundles, a launchd with notifyd and our configd job
pkill -9 -x configd; pkill -9 -x launchd; pkill -9 -x notifyd; sleep 2
mount | grep -q ' /Library (' || { mkdir -p /tmp/lib; mount -t tmpfs tmpfs /tmp/lib; cp -Rp /Library/. /tmp/lib/; mount_nullfs /tmp/lib /Library; }
mkdir -p /Library/Preferences/SystemConfiguration
[ -d /var/cfgd/apple-bundles ] || { mkdir /var/cfgd/apple-bundles; cp -R /System/Library/SystemConfiguration/. /var/cfgd/apple-bundles/; }
rm -rf /System/Library/SystemConfiguration/*; tar -C /System/Library -xf /var/cfgd/bundles.tar
: > /var/cfgd/configd.log
cd /tmp && daemon -f -o /var/cfgd/launchd.log /sbin/launchd /usr/sbin/notifyd /var/cfgd/com.apple.configd.plist < /dev/null > /dev/null 2>&1
sleep 8
