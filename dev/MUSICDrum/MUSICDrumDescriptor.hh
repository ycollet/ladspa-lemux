/* $Id: MUSICDrumDescriptor.hh,v 1.2 2003/08/08 12:05:13 andete Exp $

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

#ifndef   __MUSICDRUMDESCRIPTOR_HH__
#define   __MUSICDRUMDESCRIPTOR_HH__

#include "LADSPAPluginDescriptor.hh"

class MUSICDrumDescriptor: public LADSPAPluginDescriptor
{
public:
	MUSICDrumDescriptor();
	virtual ~MUSICDrumDescriptor();

	virtual LADSPAPluginInstance* create(unsigned long SampleRate);
};

#endif // __MUSICDRUMDESCRIPTOR_HH__
