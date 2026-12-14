cmake_minimum_required(VERSION 3.10)
project(omci_wireshark_plugin C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WIRESHARK REQUIRED wireshark)

add_library(omci MODULE
    src/plugin.c
    src/packet-omci.c
    src/packet-omci-tibit.c
    src/packet-omci-brcm.c
    src/omci-relationship.c
    src/omci-sequence.c
    src/omci-flowgraph.c
    src/omci-svg.c
    src/omci-menu.c
    src/omci-me-anig.c
    src/omci-me-cardholder.c
    src/omci-me-ontdata.c
    src/omci-me-circuitpack.c
    src/omci-me-softwareimage.c
    src/omci-me-oltg.c
    src/omci-me-macbridgeportdesignationdata.c
    src/omci-me-macbridgeportfiltertabledata.c
    src/omci-me-macbridgeportfilterpreassigntable.c
    src/omci-me-pptppotsuni.c
    src/omci-me-pptpvideouni.c
    src/omci-me-veip.c
    src/omci-me-gemportpmhistorydata.c
    src/omci-me-galtdmprofile.c
    src/omci-me-thresholddata1.c
    src/omci-me-thresholddata2.c
    src/omci-me-protectiondata.c
    src/omci-me-portmappingpackageg.c
    src/omci-me-dot1ratelimiter.c
    src/omci-me-ethernetpmhistorydata.c
    src/omci-me-macbridgepmhistorydata.c
    src/omci-me-macbridgeportpmhistorydata.c
    src/omci-me-ethernetpmhistorydata2.c
    src/omci-me-ethernetpmhistorydata3.c
    src/omci-me-ethernetpmhistorydata4.c
    src/omci-me-ethernetframepmhistorydatads.c
    src/omci-me-ethernetframepmhistorydataus.c
    src/omci-me-ethernetframeextendedpm64bit.c
    src/omci-me-galtdmpmhistorydata.c
    src/omci-me-galethernetpmhistorydata.c
    src/omci-me-fecpmhistorydata.c
    src/omci-me-enhancedfecpmhistorydata.c
    src/omci-me-multicastsubscribermonitor.c
    src/omci-me-voiceserviceprofile.c
    src/omci-me-iphostconfigdata.c
    src/omci-me-iphostpmhistorydata.c
    src/omci-me-tcpudpconfigdata.c
    src/omci-me-networkaddress.c
    src/omci-me-voipconfigdata.c
    src/omci-me-voipvoicectp.c
    src/omci-me-callcontrolpmhistorydata.c
    src/omci-me-voiplinestatus.c
    src/omci-me-voipmediaprofile.c
    src/omci-me-rtpprofiledata.c
    src/omci-me-rtppmhistorydata.c
    src/omci-me-networkdialplantable.c
    src/omci-me-voipapplicationserviceprofile.c
    src/omci-me-authenticationsecuritymethod.c
    src/omci-me-sipagentconfigdata.c
    src/omci-me-sipuserdata.c
    src/omci-me-ipv6hostconfigdata.c
    src/omci-me-largestring.c
    src/omci-me-ontremotedebug.c
    src/omci-me-equipmentprotectionprofile.c
    src/omci-me-equipmentextensionpackage.c
    src/omci-me-omci.c
    src/omci-me-dot1xportextensionpackage.c
    src/omci-me-dot1xconfigurationprofile.c
    src/omci-me-dot1xpmhistorydata.c
    src/omci-me-dot1agmep.c
    src/omci-me-filetransfercontroller.c
    src/omci-me-pptpethernetuni.c
    src/omci-me-macbridgeserviceprofile.c
    src/omci-me-macbridgeportconfigdata.c
    src/omci-me-vlantaggingfilterdata.c
    src/omci-me-8021pmapperserviceprofile.c
    src/omci-me-onupowershedding.c
    src/omci-me-evtocd.c
    src/omci-me-onug.c
    src/omci-me-onu2g.c
    src/omci-me-tcont.c
    src/omci-me-unig.c
    src/omci-me-gemiwtp.c
    src/omci-me-gemportnetworkctp.c
    src/omci-me-galethernetprofile.c
    src/omci-me-priorityqueueg.c
    src/omci-me-trafficschedulerg.c
    src/omci-me-trafficdescriptor.c
    src/omci-me-multicastgemiwtp.c
    src/omci-me-multicastoperprofile.c
    src/omci-me-multicastsubscriberconfiginfo.c
    src/omci-me-ethernetframeextendedpm.c
    src/omci-me-gemportnetworkctppmhistorydata.c
)

target_include_directories(omci PRIVATE ${WIRESHARK_INCLUDE_DIRS})
# -Wno-missing-field-initializers: every omci_attribute_t table relies on
# trailing fields (formatter, set_by_create) defaulting from zero-init for
# entries that don't need them - that's the documented, intentional pattern
# in omci-me.h, not an oversight.
target_compile_options(omci PRIVATE ${WIRESHARK_CFLAGS_OTHER} -Wall -Wextra -Wno-missing-field-initializers)
target_link_libraries(omci PRIVATE ${WIRESHARK_LIBRARIES})
set_target_properties(omci PROPERTIES PREFIX "" OUTPUT_NAME "omci")

if(NOT DEFINED WIRESHARK_PLUGIN_INSTALL_DIR)
    pkg_get_variable(WIRESHARK_PLUGIN_INSTALL_DIR wireshark plugindir)
endif()

message(STATUS "Wireshark plugin dir: ${WIRESHARK_PLUGIN_INSTALL_DIR}")

install(TARGETS omci
        LIBRARY DESTINATION "${WIRESHARK_PLUGIN_INSTALL_DIR}/epan")
