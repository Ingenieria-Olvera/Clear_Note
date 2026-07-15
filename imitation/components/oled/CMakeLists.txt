# CMakeLists.txt for the oled component.
#
# This is what tells ESP-IDF's build system "this folder is a reusable
# component" — every folder under components/ that has one of these gets
# automatically discovered and built as its own library, then linked into
# whatever else in the project uses it.
#
# idf_component_register() is the ESP-IDF-provided CMake function that does
# the actual registration. Its arguments:
idf_component_register(
    SRCS "oled.c"              # the .c files that make up this component's
                                # implementation — NOT the header, headers
                                # aren't compiled on their own
    INCLUDE_DIRS "include"     # which directory OTHER components/main can
                                # #include from. Only "include/" is exposed —
                                # this is the enforcement mechanism for the
                                # public/private split described in oled.h:
                                # nothing outside this folder can ever
                                # #include oled.c directly, only oled.h.
    REQUIRES driver            # this component depends on ESP-IDF's "driver"
                                # component (gpio.h, spi_master.h live there).
                                # Declaring this explicitly — rather than
                                # relying on it being available by accident
                                # because some OTHER component already pulled
                                # it in — is what keeps this component
                                # portable to a different project later.
)
