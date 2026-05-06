# $Id: GNUmakefile,v 1.13 2003/09/19 13:03:35 andete Exp $
#
#lemux - LADSPA instrument plugins based on openMSX devices
#
#(c) 2003 Joost Yervante Damad <joost@lumatec.be>
#
#This program is free software; you can redistribute it and/or modify
#it under the terms of the GNU General Public License as published by
#the Free Software Foundation; either version 2 of the License, or
#(at your option) any later version.
#
#This program is distributed in the hope that it will be useful,
#but WITHOUT ANY WARRANTY; without even the implied warranty of
#MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#GNU General Public License for more details.
#
#You should have received a copy of the GNU General Public License
#along with this program; if not, write to the Free Software
#Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

VERSION=0.2
NAME=lemux

LIBS = -Ldev/SID/resid/.libs -lresid
INCLUDES = -Ibase -I. -Idev/SID/resid

CC = gcc
CXX = g++

CFLAGS = -g -O0 $(INCLUDES) -Wall
CXXFLAGS = $(CFLAGS)
LDFLAGS = $(LIBS) -shared

ANALYSEPLUGIN=analyseplugin

SIDLIB = dev/SID/resid/.libs/libresid.a

.PHONY: all checkgcc clean spotless realclean distclean mrproper diff gprof.txt depclean dist

SRC := $(sort $(wildcard *.cc))
HDR := $(sort $(wildcard *.hh))

SRC += $(sort $(wildcard base/*.cc))
HDR += $(sort $(wildcard base/*.hh))
SRC += $(sort $(wildcard dev/CVFreq/*.cc))
HDR += $(sort $(wildcard dev/CVFreq/*.hh))
SRC += $(sort $(wildcard dev/PSG/*.cc))
HDR += $(sort $(wildcard dev/PSG/*.hh))
SRC += $(sort $(wildcard dev/SCC/*.cc))
HDR += $(sort $(wildcard dev/SCC/*.hh))
SRC += $(sort $(wildcard dev/MUSIC/*.cc))
HDR += $(sort $(wildcard dev/MUSIC/*.hh))
SRC += $(sort $(wildcard dev/MUSICDrum/*.cc))
HDR += $(sort $(wildcard dev/MUSICDrum/*.hh))
SRC += $(sort $(wildcard dev/SID/*.cc))
HDR += $(sort $(wildcard dev/SID/*.hh))

OBJ := $(addprefix gen/obj/, $(notdir $(SRC:.cc=.o)))

all: $(SIDLIB) gen/presets.cc gen/$(NAME).so

vpath %.cc base dev/CVFreq dev/PSG dev/SCC dev/MUSIC dev/MUSICDrum dev/SID
vpath %.hh base dev/CVFreq dev/PSG dev/SCC dev/MUSIC dev/MUSICDrum dev/SID

ifeq ($(MAKECMDGOALS),)
  MYMAKECMDGOALS = x
else
  MYMAKECMDGOALS = $(MAKECMDGOALS)
endif

ifneq ($(filter-out clean spotless realclean distclean mrproper checkgcc issues diff tags,$(MYMAKECMDGOALS)),)
  -include $(addprefix gen/dep/, $(notdir $(OBJ:.o=.d)))
endif

gen/dep/%.d: %.cc
	@mkdir -p gen/dep/
	@echo "<dep| $<"
	@$(CC) -M -MG $(CFLAGS) $< | sed -e 's@ /[^ ]*@@g' -e 's@^\(.*\)\.o:@gen/dep/\1.d gen/obj/\1.o:@' > $@

gen/obj/%.o: %.cc
	@mkdir -p gen/obj/
	@echo "|cmp> $<"
	@$(CXX) -c $(CXXFLAGS) $< -o $@

gen/$(NAME).so: $(OBJ)
	@echo "=lnk= $@"
	@$(CXX) $(CXXFLAGS) -o $@ $(OBJ) $(LDFLAGS)
	-@$(ANALYSEPLUGIN) ./$@ 2>&1 | c++filt

clean:
	-$(MAKE) -C dev/SID/resid clean
	-rm -rf gen
	-rm -f *~ make.log parser

gen/presets.cc: input/scc_presets.c input/kvii.c
	$(CC) $< -o gen/gen_scc_presets
	./gen/gen_scc_presets > gen/presets.cc 2> gen/scc_presets.txt

dist:
	@$(MAKE) clean
	@rm -f ../$(NAME).tar.gz
	@rm -f $(NAME)-$(VERSION).tar.gz
	@(cd .. && tar czf $(NAME).tar.gz $(NAME))
	@tar xzf ../$(NAME).tar.gz
	@(cd $(NAME) && find . -name CVS | xargs rm -rf)
	@mv $(NAME) $(NAME)-$(VERSION)
	@tar czf $(NAME)-$(VERSION).tar.gz $(NAME)-$(VERSION)
	@ls -l $(NAME)-$(VERSION).tar.gz
	@rm -rf $(NAME)-$(VERSION)

depclean:
	rm -rf gen/dep

$(SIDLIB):
	@(cd dev/SID/resid && ./configure)
	@$(MAKE) -C dev/SID/resid
