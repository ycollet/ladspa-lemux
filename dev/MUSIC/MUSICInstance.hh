/* $Id: MUSICInstance.hh,v 1.4 2003/08/08 10:18:06 andete Exp $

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

#ifndef   __MUSICINSTANCE_HH__
#define   __MUSICINSTANCE_HH__

#include <math.h>

#include "LADSPAPluginInstance.hh"

typedef unsigned char byte;

#define NUM_CHANNELS (1)

class MUSICInstance: public LADSPAPluginInstance
{
public:
	MUSICInstance(unsigned long sampleRate);
	virtual ~MUSICInstance();

	virtual void connect_port(unsigned long port, LADSPA_Data* dataLocation);
	virtual void activate();
	virtual void run(unsigned long SampleCount);

private:

	// ladspa ports:
	LADSPA_Data* port_freq;					//  0
	LADSPA_Data* port_amp;					//  1
	LADSPA_Data* port_preset;				//  2
	LADSPA_Data* port_sustain;				//  3
	LADSPA_Data* port_c_am;					//  4
	LADSPA_Data* port_c_vibrato;			//  5
	LADSPA_Data* port_c_percussive;			//  6
	LADSPA_Data* port_c_rate_key_scale;		//  7
	LADSPA_Data* port_c_wave_multiply;		//  8
	LADSPA_Data* port_c_key_scale_level;	//  9
	LADSPA_Data* port_c_distortion_waveform;// 10
	LADSPA_Data* port_c_env_a;				// 11
	LADSPA_Data* port_c_env_d;				// 12
	LADSPA_Data* port_c_env_s;				// 13
	LADSPA_Data* port_c_env_r;				// 14
	LADSPA_Data* port_m_am;					// 15
	LADSPA_Data* port_m_vibrato;			// 16
	LADSPA_Data* port_m_percussive;			// 17
	LADSPA_Data* port_m_rate_key_scale;		// 18
	LADSPA_Data* port_m_wave_multiply;		// 19
	LADSPA_Data* port_m_key_scale_level;	// 20
	LADSPA_Data* port_m_total_level;		// 21
	LADSPA_Data* port_m_distortion_waveform;// 22
	LADSPA_Data* port_m_fm_feedback;		// 23
	LADSPA_Data* port_m_env_a;				// 24
	LADSPA_Data* port_m_env_d;				// 25
	LADSPA_Data* port_m_env_s;				// 26
	LADSPA_Data* port_m_env_r;				// 27
	LADSPA_Data* port_output;				// 28
	LADSPA_Data* port_gate;					// 29

	LADSPA_Data port_freq_bak;
	LADSPA_Data port_gate_bak;
	LADSPA_Data port_preset_bak;
	LADSPA_Data port_amp_bak;

	// constants
	const unsigned long sampleRate;

	// emulation control methods
	void reset();
	void setSampleRate();
	void writeReg(byte r, byte v);
	short maxVolume;

	class Slot
	{
	public:
		Slot();

		inline int volume_calc(byte LFO_AM);
		inline void KEY_ON (byte key_set);
		inline void KEY_OFF(byte key_clr);

		byte ar;	// attack rate: AR<<2
		byte dr;	// decay rate:  DR<<2
		byte rr;	// release rate:RR<<2
		byte KSR;	// key scale rate
		byte ksl;	// keyscale level
		byte ksr;	// key scale rate: kcode>>KSR
		byte mul;	// multiple: mul_tab[ML]

		// Phase Generator
		int phase;	// frequency counter
		int freq;	// frequency counter step
		byte fb_shift;	// feedback shift value
		int op1_out[2];	// slot1 output for feedback

		// Envelope Generator
		byte eg_type;	// percussive/nonpercussive mode
		byte state;	// phase type
		int TL;		// total level: TL << 2
		int TLL;	// adjusted now TL
		int volume;	// envelope counter
		int sl;		// sustain level: sl_tab[SL]

		byte eg_sh_dp;	// (dump state)
		byte eg_sel_dp;	// (dump state)
		byte eg_sh_ar;	// (attack state)
		byte eg_sel_ar;	// (attack state)
		byte eg_sh_dr;	// (decay state)
		byte eg_sel_dr;	// (decay state)
		byte eg_sh_rr;	// (release state for non-perc.)
		byte eg_sel_rr;	// (release state for non-perc.)
		byte eg_sh_rs;	// (release state for perc.mode)
		byte eg_sel_rs;	// (release state for perc.mode)

		byte key;	// 0 = KEY OFF, >0 = KEY ON

		// LFO
		byte AMmask;	// LFO Amplitude Modulation enable mask
		byte vib;	// LFO Phase Modulation enable flag (active high)

		int wavetable;	// waveform select
	};

	class Channel
	{
	public:
		Channel();
		inline int chan_calc(byte LFO_AM);
		inline void CALC_FCSLOT(Slot *slot);

		Slot slots[2];
		// phase generator state
		int block_fnum;	// block+fnum
		int fc;		// Freq. freqement base
		int ksl_base;	// KeyScaleLevel Base step
		byte kcode;	// key code (for key scaling)
		byte sus;	// sus on/off (release speed in percussive mode)
	};


	// internal methods:

	void init_tables();

	inline void advance_lfo();
	inline void advance();
	inline int rhythm_calc(bool noise);

	inline void set_mul(byte slot, byte v);
	inline void set_ksl_tl(byte chan, byte v);
	inline void set_ksl_wave_fb(byte chan, byte v);
	inline void set_ar_dr(byte slot, byte v);
	inline void set_sl_rr(byte slot, byte v);
	void load_instrument(byte chan, byte slot, byte* inst);
	void update_instrument_zero(byte r);
	void setRhythmMode(bool newMode);


	// internal var:
	Channel channels[9]; 
	// JYD 5/8/2003: but only use 1!

	byte instvol_r[9]; // // instrument/volume (or volume/volume in percussive mode)
	// JYD 5/8/2003: but only use 1!

	unsigned eg_cnt;		// global envelope generator counter
	unsigned eg_timer;		// global envelope generator counter works at frequency = chipclock/72
	unsigned eg_timer_add;	    	// step of eg_timer

	bool rhythm;			// Rhythm mode

	// LFO
	unsigned lfo_am_cnt;
	unsigned lfo_am_inc;
	unsigned lfo_pm_cnt;
	unsigned lfo_pm_inc;

	int noise_rng;		// 23 bit noise shift register
	int noise_p;		// current noise 'phase'
	int noise_f;		// current noise period

	// instrument settings
	//   0     - user instrument
	//   1-15  - fixed instruments
	//   16    - bass drum settings
	//   17-18 - other percussion instruments
	byte inst_tab[19][8];

	int fn_tab[1024];		// fnumber->increment counter

	byte LFO_AM;
	byte LFO_PM;

	byte reg_copy[0x40]; // internal register copy, needed to evaluate when a LADSPA control has changed
};

#endif // __MUSICINSTANCE_HH__
