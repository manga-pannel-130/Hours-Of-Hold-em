function loadEngine(bytes){
 const memory=new WebAssembly.Memory({initial:4});
 const instance=new WebAssembly.Instance(new WebAssembly.Module(bytes),{env:{__linear_memory:memory,__stack_pointer:new WebAssembly.Global({value:"i32",mutable:true},240000),__indirect_function_table:new WebAssembly.Table({initial:8,element:"anyfunc"})}});
 const api=instance.exports;
 return {api,state:new Int32Array(memory.buffer,api.ptr(),91)};
}
