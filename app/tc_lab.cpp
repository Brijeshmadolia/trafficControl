#include <iostream>
#include <cstdlib>
#include <string>
#include <net/if.h>

#include <netlink/netlink.h>
#include <netlink/route/link.h>
#include <netlink/route/qdisc.h>
#include <netlink/route/tc.h>
#include <linux/pkt_sched.h>

static void usage(const char* prog) {
    std::cout
        << "Usage:\n"
        << "  " << prog << " show [interface]\n"
        << "  " << prog << " add-fq-codel <interface>\n"
        << "  " << prog << " help\n\n"    
        << "add-fq-codel uses libnl to install a root fq_codel qdisc.\n"
        << "Use the tc command for additional experiments, e.g. HTB/TBF/flower.\n";
}
         
int main(int argc, char** argv) {
    if (argc < 2 || std::string(argv[1]) == "help") {
        usage(argv[0]);
        return 0;
    }
            
    const std::string command = argv[1];
        
    if (command == "show") {
        const std::string iface = (argc >= 3) ? argv[2] : "eth1";
        std::string cmd = "tc -s qdisc show dev " + iface;
        return std::system(cmd.c_str());
    }

    if (command == "add-fq-codel") {
        if (argc != 3) {
            usage(argv[0]);
            return 2;
        }

        const char* iface = argv[2];
        if (if_nametoindex(iface) == 0) {
            std::cerr << "Interface not found: " << iface << "\n";
            return 2;
        }

        nl_sock* sock = nl_socket_alloc();
        if (!sock) {
            std::cerr << "nl_socket_alloc failed\n";
            return 1;
        }

        int rc = nl_connect(sock, NETLINK_ROUTE);
        if (rc < 0) {
            std::cerr << "nl_connect: " << nl_geterror(rc) << "\n";
            nl_socket_free(sock);
            return 1;
        }

        rtnl_link* link = nullptr;
        rc = rtnl_link_get_kernel(sock, 0, iface, &link);
        if (rc < 0) {
            std::cerr << "rtnl_link_get_kernel: " << nl_geterror(rc) << "\n";
            nl_socket_free(sock);
            return 1;
        }

        rtnl_qdisc* qdisc = rtnl_qdisc_alloc();
        if (!qdisc) {
            std::cerr << "rtnl_qdisc_alloc failed\n";
            rtnl_link_put(link);
            nl_socket_free(sock);
            return 1;
        }

        rtnl_tc_set_link(TC_CAST(qdisc), link);
        rtnl_tc_set_parent(TC_CAST(qdisc), TC_H_ROOT);
        rtnl_tc_set_kind(TC_CAST(qdisc), "fq_codel");

        rc = rtnl_qdisc_add(sock, qdisc, NLM_F_CREATE | NLM_F_REPLACE);
        if (rc < 0) {
            std::cerr << "rtnl_qdisc_add: " << nl_geterror(rc) << "\n";
        } else {
            std::cout << "Installed root fq_codel qdisc on " << iface
                      << " using libnl\n";
        }

        rtnl_qdisc_put(qdisc);
        rtnl_link_put(link);
        nl_socket_free(sock);
        return rc < 0 ? 1 : 0;
    }

    usage(argv[0]);
    return 2;
}

