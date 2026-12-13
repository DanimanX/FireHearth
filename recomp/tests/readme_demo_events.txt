# README demo (assets/recomp_demo.gif): walk, cast Fire Arrow twice with C, browse the menu.
# Start state: a Cephiro forest (stage 8), Hikaru with 3 spells and 20/20 MP (set by poke).
#   firehearth --hle-bios --load-state start.fhs --events readme_demo_events.txt --record rec --record-every 2 --frames 450
#   ffmpeg -framerate 30 -i rec/%06d.bmp -vf "fps=20,scale=720:-1:flags=lanczos,split[a][b];[a]palettegen=max_colors=200:stats_mode=diff[p];[b][p]paletteuse=dither=bayer:bayer_scale=4:diff_mode=rectangle" demo.gif
20 keydown Up
75 keyup Up
90 keydown C
96 keyup C
160 keydown C
166 keyup C
220 keydown Right
250 keyup Right
270 key Escape
310 key E
350 key E
390 key Down
420 key Down
450 key E
490 key E
530 key Escape
550 keydown Left
590 keyup Left
600 keydown Down
640 keyup Down
