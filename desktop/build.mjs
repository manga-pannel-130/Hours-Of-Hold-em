import {packager} from '@electron/packager';
import {execFileSync as run} from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import pkg from './package.json' with {type:'json'};

const [platform = process.platform, arch = process.arch] = process.argv.slice(2);
const name = 'Hours Of Holdem';
const target = {darwin:'macOS',win32:'Windows',linux:'Linux'}[platform];
if (!target || !['x64','arm64'].includes(arch)) throw Error('Unsupported target');
const dir = path.resolve('stage');
const dist = path.resolve('dist');
for (const folder of [dir,dist]) fs.mkdirSync(folder,{recursive:true});
const {devDependencies, scripts, ...manifest} = pkg;
fs.writeFileSync('stage/package.json',JSON.stringify(manifest));
for(const file of ['main.cjs','../web/HoursOfHoldem.html','icons/owl.png'])
  fs.copyFileSync(file,path.join(dir,path.basename(file)));
const [folder] = await packager({
  icon: platform === 'linux' ? undefined : path.resolve('icons/owl'),
  electronZipDir:process.env.ELECTRON_ZIP_DIR,
  dir, name, platform, arch, out:path.resolve('out'), overwrite:true,
  electronVersion:devDependencies.electron, prune:false,
  appBundleId:'io.github.manga-pannel-130.hoursofholdem',
  executableName:'HoursOfHoldem'
});
const base = path.join(dist,'HoursOfHoldem-'+pkg.version+'-'+target+'-'+arch);
const cwd = path.dirname(folder);
if(platform==='linux'){
  for (const file of ['icons/owl.png','install-launcher.sh']) fs.copyFileSync(file,path.join(folder,path.basename(file)));
  run('tar',['-czf',base+'.tar.gz',path.basename(folder)],{cwd,stdio:'inherit'});
}else{
  if(platform==='darwin'){
    const bundle = path.join(folder,name+'.app');
    if(process.platform==='darwin') run('codesign',['--force','--deep','--sign','-',bundle]);
    else run('rcodesign',['sign',bundle],{stdio:'inherit'});
  }
  fs.rmSync(base+'.zip',{force:true});
  run('zip',['-qry',base+'.zip',path.basename(folder)],{cwd,stdio:'inherit'});
}
