/* $Id: CVFreqInstance.hh,v 1.1 2003/08/05 12:57:53 andete Exp $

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

#ifndef   __CVFreqINSTANCE_HH__
#define   __CVFreqINSTANCE_HH__

#include <math.h>

#include "LADSPAPluginInstance.hh"

class CVFreqInstance: public LADSPAPluginInstance
{
public:
	CVFreqInstance(unsigned long sampleRate);
	virtual ~CVFreqInstance();

	virtual void connect_port(unsigned long port, LADSPA_Data* dataLocation);
	virtual void activate();
	virtual void run(unsigned long SampleCount);

private:

	// ladspa ports:
	LADSPA_Data* port_cv;				//  0
	LADSPA_Data* port_freq;				//  1

	unsigned long sampleRate;
};

#endif // __CVFreqINSTANCE_HH__
