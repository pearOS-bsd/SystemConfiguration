/* The VPN connection states ip_plugin.c switches on; their header (a VPN controller of the Mac) is not open.  Nothing on pearOS publishes a VPN status entity, so no
 * value here is compared with a real one; take the Mac's numbers when a VPN controller exists. */
#pragma once
enum { VPN_IDLE = 0, VPN_LOADING, VPN_LOADED, VPN_UNLOADING, VPN_RUNNING };
