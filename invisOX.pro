TEMPLATE = subdirs

SUBDIRS += ui \
	engine \
	interp

ui.depends = interp \
		engine

