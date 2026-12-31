user: makefile_multi
	$(MAKE) -f $<
home: makefile_multi
	$(MAKE) -f $< HOME_HOOK_ON=1
	(cd psp/homehookprx; make all)
adhoc: makefile_multi
	$(MAKE) -f $< USE_ADHOC=1
mehome: makefile_multi
	$(MAKE) -f $< ME_ACTIVE=1 HOME_HOOK_ON=1
	(cd psp/mediaengineprx; make all)
	(cd psp/homehookprx; make all)
me: makefile_multi
	$(MAKE) -f $< ME_ACTIVE=1
	(cd psp/mediaengineprx; make all)
mehomeadhoc: makefile_multi
	$(MAKE) -f $< ME_ACTIVE=1 HOME_HOOK_ON=1 USE_ADHOC=1
	(cd psp/mediaengineprx; make all)
	(cd psp/homehookprx; make all)
	
# These compile without BUILD_PRX.
mefat: makefile_multi
	$(MAKE) -f $< ME_ACTIVE=1 HOME_HOOK_ON=1 USE_ADHOC=1 FAT_SUPPORT=1
cm: makefile_multi
	$(MAKE) -f $< USE_ADHOC=1 FAT_SUPPORT=1
	
clean: makefile_multi
	$(MAKE) -f $< clean
	(cd psp/mediaengineprx; make clean)
	(cd psp/homehookprx; make clean)
	rm -f mediaengine.prx homehook.prx

release: clean
	mkdir -p Release/snes9xTYLcm_mod/DATA Release/snes9xTYLme_mod/DATA
	cp -p data/snesadvance.dat Release/snes9xTYLme_mod/DATA
	cp -p data/snesadvance.dat Release/snes9xTYLcm_mod/DATA
	cp -p README.md CHANGELOG.md Release
	$(MAKE) clean && $(MAKE) cm || exit 1
	cp -p EBOOT.PBP Release/snes9xTYLcm_mod
	$(MAKE) clean && $(MAKE) mehomeadhoc || exit 1
	cp -p EBOOT.PBP mediaengine.prx homehook.prx Release/snes9xTYLme_mod
	(cd Release; zip -r snes9xTYL_mod.zip Releases.md README.md CHANGELOG.md snes9xTYLcm_mod snes9xTYLme_mod)
