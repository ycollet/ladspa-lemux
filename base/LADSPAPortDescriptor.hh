/* $Id: LADSPAPortDescriptor.hh,v 1.2 2003/08/08 16:19:32 andete Exp $

lemux - LADSPA instrument plugins based on openMSX devices

(c) 2003 Joost Yervante Damad <joost@lumatec.be>

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

*/

#ifndef   __LADSPAPORTDESCRIPTOR_HH__
#define   __LADSPAPORTDESCRIPTOR_HH__

#include <string>

#include <ladspa.h>

class LADSPAPortDescriptor
{
public:
	LADSPAPortDescriptor(
		const std::string &name,
		LADSPA_PortDescriptor type,
		LADSPA_PortRangeHintDescriptor rangehintdesc=0,
		LADSPA_Data lowerbound=0,
		LADSPA_Data upperbound=0
		);

	const std::string& getName();
	const LADSPA_PortDescriptor& getType();
	const LADSPA_PortRangeHint& getRangeHint();
	

	enum {
		Input   = LADSPA_PORT_INPUT,
		Output  = LADSPA_PORT_OUTPUT,
		Control = LADSPA_PORT_CONTROL,
		Audio   = LADSPA_PORT_AUDIO,
	};

	enum {
		BoundedBelow   = LADSPA_HINT_BOUNDED_BELOW,
		BoundedAbove   = LADSPA_HINT_BOUNDED_ABOVE,
		Toggled        = LADSPA_HINT_TOGGLED,
		SampleRate     = LADSPA_HINT_SAMPLE_RATE,
		Logarithmic    = LADSPA_HINT_LOGARITHMIC,
		Integer        = LADSPA_HINT_INTEGER,
		DefaultMask    = LADSPA_HINT_DEFAULT_MASK,
		DefaultNone    = LADSPA_HINT_DEFAULT_NONE,
		DefaultMinimum = LADSPA_HINT_DEFAULT_MINIMUM,
		DefaultLow     = LADSPA_HINT_DEFAULT_LOW,
		DefaultMiddle  = LADSPA_HINT_DEFAULT_MIDDLE,
		DefaultHigh    = LADSPA_HINT_DEFAULT_HIGH,
		DefaultMaximum = LADSPA_HINT_DEFAULT_MAXIMUM,
		Default0       = LADSPA_HINT_DEFAULT_0,
		Default1       = LADSPA_HINT_DEFAULT_1,
		Default100     = LADSPA_HINT_DEFAULT_100,
		Default440     = LADSPA_HINT_DEFAULT_440,
	};

private:
	const std::string name;
	const LADSPA_PortDescriptor type;
	LADSPA_PortRangeHint range_hint;
	const LADSPA_PortRangeHintDescriptor rangeType;
	const LADSPA_Data lowerBound;
	const LADSPA_Data upperBound;
};

// Utilities
LADSPAPortDescriptor* newBoolPortDescriptor(const char* name, bool defaultv=false);
LADSPAPortDescriptor* newRangePortDescriptor(const char* name, int min, int max);

#endif // __LADSPAPORTDESCRIPTOR_HH__
