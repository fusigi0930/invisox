TEMPLATE = subdirs

SUBDIRS += luainterp \
		   cinterp \
		   interp_comm
luainterp.depends = interp_comm
cinterp.depends = interp_comm
