-- FireHearth MAME Lua trace script for Sega Saturn (Master & Slave SH-2)
--
-- Usage (requires a user-supplied Sega Saturn BIOS in MAME's rompath):
--   FIREHEARTH_TRACE_OUT=work/mame_trace_pcs.txt \
--   mame saturn -cdrom baserom/usa/<disc>.cue -autoboot_script tools/mame_trace.lua
--
-- Captures executed SH-2 PCs inside 1ST_READ.BIN (0x06004000..0x060D0000)
-- and dumps periodic VDP1/VDP2/SCU hardware register snapshots for dynamic
-- oracle verification and Gate 2 symbol seeding (tools/trace_mame.py seed).

local BASE_ADDR = 0x06004000
local END_ADDR  = 0x060D0000

local out_path = os.getenv("FIREHEARTH_TRACE_OUT") or "work/mame_trace_pcs.txt"
local snap_path = os.getenv("FIREHEARTH_SNAP_OUT") or "work/mame_hw_snap.txt"

local seen_pcs = {}
local pc_count = 0
local frame_count = 0

local function record_pc(pc)
    if pc >= BASE_ADDR and pc < END_ADDR and not seen_pcs[pc] then
        seen_pcs[pc] = true
        pc_count = pc_count + 1
    end
end

local function flush_pcs()
    local f = io.open(out_path, "w")
    if not f then return end
    local sorted = {}
    for pc, _ in pairs(seen_pcs) do
        table.insert(sorted, pc)
    end
    table.sort(sorted)
    f:write("# FireHearth MAME SH-2 PC trace (0x06004000..0x060D0000)\n")
    for _, pc in ipairs(sorted) do
        f:write(string.format("0x%08X\n", pc))
    end
    f:close()
end

local function snapshot_hw(maincpu)
    local mem = maincpu.spaces["program"]
    if not mem then return end
    local f = io.open(snap_path, "a")
    if not f then return end
    local vdp1_tv = mem:read_u16(0x25D00000)
    local vdp2_tv = mem:read_u16(0x25F80000)
    local scu_ims = mem:read_u32(0x25FE00A0)
    f:write(string.format("frame=%d pcs=%d vdp1_tvmr=0x%04X vdp2_tvmd=0x%04X scu_ims=0x%08X\n",
        frame_count, pc_count, vdp1_tv, vdp2_tv, scu_ims))
    f:close()
end

emu.register_frame_done(function()
    local mach = manager.machine
    if not mach then return end
    frame_count = frame_count + 1

    local maincpu = mach.devices[":maincpu"]
    if maincpu and maincpu.state["PC"] then
        record_pc(maincpu.state["PC"].value)
    end
    local slave = mach.devices[":slave"]
    if slave and slave.state["PC"] then
        record_pc(slave.state["PC"].value)
    end

    if frame_count % 60 == 0 then
        flush_pcs()
        if maincpu then
            snapshot_hw(maincpu)
        end
    end
end, "firehearth_trace_frame")

if emu.add_machine_stop_notifier then
    emu.add_machine_stop_notifier(function()
        flush_pcs()
    end)
elseif emu.register_stop then
    emu.register_stop(function()
        flush_pcs()
    end, "firehearth_trace_stop")
end
