-- wega_boot.lua: boot WEGA from the hard disk of the P8000 in MAME to multi-user and log in (increment 180; the native build).
--
--   mame p8000_16 -window -nothrottle -hard DISK.chd -autoboot_script host/mame/wega_boot.lua
--   WEGA_CMD='cd /z/src ; make OLDROOT=/z/oldroot PREFIX=/z/install all install >& /z/make.log' mame ...   also type this command
--
-- The console is the terminal of the P8000 (slot rs232, adm31, the default): the script types through the natural keyboard
-- of MAME (the terminal turns the characters into its key codes) and reads the screen from the refresh memory of the
-- terminal (data memory 1000-177F of its Z8, 24 rows of 80 characters). A step waits until more rows hold its text than
-- when it began, then types its answer.
-- The way (mame/LOG.md of the repository P8000, section 7): RETURN at the 8-bit monitor; no floppy in the drive: DISK ERROR and
-- its prompt, X starts the 16-bit board; NMI at "Press NMI": the hardware test, then the monitor boots md(0,16000)wega by
-- itself; rc checks the file systems, multi-user; login wega, password root.
-- Without a disk in the drive: a floppy in drive 0 would make the 8-bit monitor boot it instead.

local steps = {
	{ "Press RETURN", "\r" },
	{ ">", "X\r" },
	{ "Press NMI", "nmi" },
	{ "login:", "wega\r" },
	{ "assword:", "root\r" },	-- then the motd (its picture has # too): the first prompt of the csh is "#1 "
	{ "#1", os.getenv("WEGA_CMD") and (os.getenv("WEGA_CMD") .. "\r") or nil },
}

local machine = manager.machine
local term = machine.devices[":rs232:adm31:mcu"]
local nmi
for _, f in pairs(machine.ioport.ports[":NMI"].fields) do nmi = f end
machine.natkeyboard.in_use = true

local function rows()
	local sp, out = term.spaces["data"], {}
	for r = 0, 23 do
		local t = {}
		for c = 0, 79 do
			local b = sp:read_u8(0x1000 + r * 80 + c) & 0x7f
			t[#t + 1] = (b >= 32 and b < 127) and string.char(b) or " "
		end
		out[#out + 1] = table.concat(t):gsub("%s+$", "")
	end
	return out
end

local function count(now, want)
	local n = 0
	for _, r in ipairs(now) do
		if r:find(want, 1, true) then n = n + 1 end
	end
	return n
end

-- before: how many rows held the text of the step when it began (the least since then: rows scroll away)
local step, before, last, release = 1, 0, 0, nil
emu.register_periodic(function()
	local t = machine.time:as_double()
	if release and t >= release then nmi:set_value(0); release = nil end
	if step > #steps or t - last < 0.5 then return end
	last = t
	local now = rows()
	local want, answer = steps[step][1], steps[step][2]
	local n = count(now, want)
	if n < before then before = n end
	if n > before then
		if answer == "nmi" then
			nmi:set_value(1); release = t + 0.3
		elseif answer then
			machine.natkeyboard:post(answer)
		end
		emu.print_info(string.format("wega_boot: %s (%.0f s)", want, t))
		step = step + 1
		if steps[step] then before = count(now, steps[step][1]) end
	end
end)
