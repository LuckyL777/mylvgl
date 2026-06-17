#!/bin/sh
tftp 192.168.101.44 -gr test_mylvgl && chmod 777 test_mylvgl && ./test_mylvgl
