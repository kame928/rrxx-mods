from pathlib import Path
import subprocess as sp,shutil
w=Path('work')
r=Path('C:/rrxx/rrxx-recomp')
sdk=r/'build/sdk'
d=r/'build/dev-release-opt'
dest=d/'redvalley'
dest.mkdir(exist_ok=True)
for f in ['rrxx.toml','rexruntime.dll','rrxx-skyfloor.exe']:shutil.copy2(d/'skyfloor'/f,dest/f.replace('skyfloor','redvalley'))
s=(sdk/'skyfloor.cpp').read_text(encoding='utf8')
key='if(mask&&groups==44&&start==468&&size[0]==26&&size[43]==3){'
assert s.count(key)==1
s=s.replace(key,key+"""
          unsigned corners[4]={0,1,2,3};
          bool located=false;
          for(unsigned vi=0;vi<rex::countof(constant_map_vertex.vertex_fetch_bitmap)*32 && !located;++vi){
            if(!(constant_map_vertex.vertex_fetch_bitmap[vi/32] & (1u<<(vi%32))))continue;
            auto vb=regs.GetVertexFetch(vi);
            unsigned addr=vb.address<<2;
            if(vb.size<224*8 || addr>0x20000000u-224*32)continue;
            auto bytes=memory_->TranslatePhysical(addr);
            if(!bytes)continue;
            unsigned map[4]{},seen=0;
            for(unsigned k=0;k<4;k++){
              auto v=bytes+56*32*k;
              unsigned x=((v[0]&127)<<8)|v[1],z=((v[8]&127)<<8)|v[9];
              if(x<0x41e8||x>0x4204||z<0x41e8||z>0x4204)break;
              map[k]=(v[0]>>7)*2+(v[8]>>7);
              seen|=1u<<map[k];
            }
            if(seen==15){for(unsigned k=0;k<4;k++)corners[k]=map[k];located=true;}
          }
          static auto rv=std::fopen("../../logs/redposts.tsv","w");
          static unsigned draws=0;
          if(rv&&draws++%60==0){std::fprintf(rv,"%x %u%u%u%u %d\\n",mask,corners[0],corners[1],corners[2],corners[3],located);std::fflush(rv);}
""").replace('1u<<which[j]','1u<<corners[which[j]]')
assert '1u<<corners[which[j]]' in s
(sdk/'redvalley.cpp').write_text(s,encoding='utf8')
src=r/'third_party/rexglue-sdk/src/graphics/d3d12/command_processor.cpp'
recipe=(w/'cuehide.py').read_text().split('commands=sp.check_output')[1].split("for f in ['rexruntime.dll'")[0]
exec("commands=sp.check_output"+recipe.replace('cuehide','redvalley'))
out=Path('outputs')
(out/'RRXX-JP-redvalley.cmd').write_text((out/'RRXX-JP-skyfloor.cmd').read_text().replace('skyfloor','redvalley'))
