/*
** FamiTracker - NES/Famicom sound tracker
** Copyright (C) 2005-2014  Jonathan Liss
** Copyright (C) 2026  The beginner-friendly FamiTracker contributors
**
** This program is free software; you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation; either version 2 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
** Library General Public License for more details.  To obtain a
** copy of the GNU Library General Public License, write to the Free
** Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
**
** Any permitted reproduction of these routines, in whole or in part,
** must bear this legend.
*/

// The free connection (/mcp/free): FamiTracker as an instrument, not a teacher.
// The songs the user liked best were made while the tools gave little advice
// (the soundtrack's first 30, 22 and 23 October 2026) or composed freely; the
// rules added since, each made from a verdict on one song, made later songs
// thinner and more alike. So this one lists the tools that do what they're
// told, says how they work and nothing about how music should be, and its
// replies tell what was done. The guided connection (/mcp) is as it was.

#include "Tools.h"

#include <algorithm>

namespace ftapi {

const std::vector<std::string> &ToolSet::FreeTools()
{
	static const char *const NAMES[] = { "get_song", "write_parts", "write_notes", "write_rows", "read_notes", "read_rows",
		"design_instrument", "add_instrument", "set_instrument", "add_sample_drums", "effects", "new_song", "open_song", "save_song",
		"set_expansion", "set_meter", "set_tempo", "set_swing", "set_key", "name_song", "name_section", "copy_bars", "insert_bars",
		"remove_bars", "transpose", "set_loop", "fix_loop", "set_pan", "set_mixer", "measure_mix", "listen", "look_at_song", "play",
		"stop", "undo", "select_track", "create_backup", "list_backups", "restore_backup", "export_for_game", "write_log",
		"read_user_notes" };
	static const std::vector<std::string> FREE(NAMES, NAMES + sizeof(NAMES) / sizeof(NAMES[0]));
	return FREE;
}

bool ToolSet::IsFreeTool(const std::string &Name)
{
	const std::vector<std::string> &Free = FreeTools();
	return std::find(Free.begin(), Free.end(), Name) != Free.end();
}

ToolInfo ToolSet::FreeInfo(const ToolInfo &Full, const std::vector<std::string> &Others)
{
	// Texts of its own where the full set's advise or promise warnings
	struct FreeText {
		const char *Name;
		const char *Description;
	};
	static const FreeText TEXTS[] = {
		{ "write_notes", "Writes one channel's notes, replacing those in the bars it covers, exactly as given (write_parts writes several "
			"channels at once). Each note lasts its beats, a gap is a rest, and a beat may fall anywhere: between rows the note waits "
			"there with Gxx. Notes that give no volume play as loud as the ones they replace. Or notes as text in steps from from_bar: "
			"\"D4 G4 A4 B4 - A4 G4 - | B4 - - - . . D5 -\", every token a step (an eighth; step sixteenth or quarter), - holds, . rests, "
			"| between bars, B4v12 a volume. Drums on the noise channel by name (kick, snare, hihat, open hihat, crash) or 0-# to F-#; "
			"on the DPCM channel add_sample_drums' (kick, snare, low tom, high tom). instrument: one of the song's, or a preset." },
		{ "measure_mix", "Measures the track as export_for_game renders it, changing nothing: the loudness (LUFS) and peak of each section "
			"and of the loop, the two sides, and each part alone against the melody." },
		{ "listen", "Renders the track's real audio and reports faults in the sound: a warble, notes out of tune, clicks, sounds that hang on, "
			"notes hardly heard, clipping, a covered melody; each with its part and bars." },
		{ "set_pan", "Sets where a channel's notes play between the speakers in the bars given: left, right, center, a place between, "
			"alternate (note by note) or spread (across the bars). Writes 8xx; the note after the bars plays where it did." },
		{ "copy_bars", "Copies bars to another place in the song: every channel by default, a number of times, moved up or down if asked. "
			"The song's own speed changes, jumps and ends stay where they are." },
	};
	ToolInfo Info = Full;
	for (size_t i = 0; i < sizeof(TEXTS) / sizeof(TEXTS[0]); ++i)
		if (Info.Name == TEXTS[i].Name) {
			Info.Description = TEXTS[i].Description;
			return Info;
		}
	Info.Description = CoreReply(Info.Description, Others);
	return Info;
}

std::string ToolSet::FreeInstructions()
{
	return
		"These tools work on the song open in the user's FamiTracker: music for the NES (two pulses, a triangle, noise and samples), "
		"often with the VRC6 (two more pulses and a sawtooth). Bars and beats count from 1; C-3 is middle C, A-3 is 440 Hz.\n"
		"This is the free connection. The music is yours: no key, form, register, density, balance or number of parts is "
		"expected here, nothing scores the song, and what you write goes in as you wrote it. The replies say what was done and "
		"what can't play. The user's ear decides.\n"
		"- write_parts writes the whole band at once, chords across channels too (\"C-4/A-3/F-3\"); write_notes one channel; "
		"write_rows the tracker's own rows, for anything else.\n"
		"- A channel plays one note at a time. A beat may fall between rows. For runs finer than the rows, set_meter with more "
		"rows_per_beat (8 or 12) before writing.\n"
		"- Any row takes up to four of FamiTracker 0.4.6's effects (effects explains them); tempo and swing can change from any bar.\n"
		"- design_instrument makes any sound: envelope, pulse width, vibrato, arpeggio. set_mixer sets the parts' levels, places, "
		"softness and space.\n"
		"- listen hears faults in the sound (clicks, warbles, notes out of tune), not whether the music is good: play it for the "
		"user and ask.\n"
		"- Without direct changes (get_song says), what you write arrives as clips for the user to place.";
}

}	// namespace ftapi
