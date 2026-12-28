/* Runs a ROM headless with scripted buttons and writes screenshots.
 * usage: shot rom script frames out_prefix every [first]
 * The script holds "frame hexkeys" lines: from that frame on, hold those keys.
 */
#include <mgba/core/core.h>
#include <mgba/core/log.h>
static void nolog(struct mLogger* l,int c,enum mLogLevel v,const char* f,va_list a){}
static struct mLogger quiet={.log=nolog};
#include <mgba-util/vfs.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
int main(int c, char** v) { mLogSetDefaultLogger(&quiet);
  struct mCore* core = mCoreCreate(mPLATFORM_GBA); mCoreInitConfig(core, NULL); core->init(core);
  color_t* video = calloc(240*160, sizeof(color_t)); core->setVideoBuffer(core, video, 240);
  core->loadROM(core, VFileOpen(v[1], O_RDONLY)); core->reset(core);
  FILE* s = fopen(v[2], "r"); long nf=-1; unsigned nk=0, k=0; if (fscanf(s,"%ld %x",&nf,&nk)!=2) nf=-1;
  long frames = atol(v[3]), every = atol(v[5]), first = c > 6 ? atol(v[6]) : 0;
  for (long f=0; f<frames; f++) {
    while (nf>=0 && f>=nf) { k=nk; if (fscanf(s,"%ld %x",&nf,&nk)!=2) nf=-1; }
    core->setKeys(core,k); core->runFrame(core);
    if (f >= first && f % every == 0) { char n[256]; snprintf(n,sizeof n,"%s_%05ld.ppm",v[4],f); FILE* o=fopen(n,"wb");
      fprintf(o,"P6\n240 160\n255\n"); for (int i=0;i<240*160;i++){ unsigned p=video[i]; fputc(p&255,o); fputc(p>>8&255,o); fputc(p>>16&255,o);} fclose(o); }
  }
  return 0;
}
