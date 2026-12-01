#ifndef ENGINE_H
#define ENGINE_H

struct p_engine_struct;
typedef struct p_engine_struct *p_engine;

p_engine init_engine(void);
void clean_engine(p_engine engine);

#endif

