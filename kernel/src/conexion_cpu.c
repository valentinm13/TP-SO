#include "../headers/conexion_cpu.h"


void iniciar_conexion_cpu(){
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_DISPATCH, kernel_log, "CPU_DISPATCH", manejar_cliente_cpu_dispatch,false);
    iniciar_servidor_en_hilo(PUERTO_ESCUCHA_INTERRUPT, kernel_log, "CPU_INTERRUPT", manejar_cliente_cpu_interrupt,false);
}

void* manejar_cliente_cpu_dispatch(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    log_debug(kernel_log, "Atendiendo cliente CPU_DISPATCH fd[%d]", fd);
    char* id = recibir_handshake_id(fd, HANDSHAKE_CPU_KERNEL_DISPATCH, kernel_log,"CPU-DISPATCH");
    if (id != NULL) {
        t_cpu* cpu = registar_cpu(id, fd, true);
        atender_cpu_dispatch(cpu);
    }
    else{
        free(id);
    }
    return NULL;
}

void atender_cpu_dispatch(t_cpu* cpu) {
    while (1) {
        int cop_op = recibir_operacion(cpu->fd_dispatch);
        switch (cop_op) {
            case SYSCALL_EXIT:
                log_debug(kernel_log, "SYSCALL EXIT de CPU[%s] - Proceso<%d>", cpu->id,cpu->proceso_actual->pid);
                log_info(kernel_log, "## (%d) - Solicitó syscall: EXIT", cpu->proceso_actual->pid);
                
                syscall_EXIT(cpu->proceso_actual);
                liberar_cpu(cpu,false);
                break;

            case SYSCALL_INIT_PROC: // No se desaloja el proceso -> no libera CPU
                log_debug(kernel_log, "SYSCALL INIT_PROC de CPU[%s] - Proceso<%d>",cpu->id,cpu->proceso_actual->pid);
                log_info(kernel_log, "## (%d) - Solicitó syscall: INIT_PROC", cpu->proceso_actual->pid);
                syscall_init_proc* syscall_init_proc = recibir_syscall_INIT_PROC(cpu->fd_dispatch);
                syscall_INIT_PROC(syscall_init_proc->archivo,syscall_init_proc->tamanio);
                liberar_syscall_INIT_PROC(syscall_init_proc);
                break;
            
            case SYSCALL_IO:
                log_debug(kernel_log, "SYSCALL IO de CPU[%s] - Proceso<%d>", cpu->id,cpu->proceso_actual->pid);
                log_info(kernel_log, "## (%d) - Solicitó syscall: IO", cpu->proceso_actual->pid);
                syscall_io* syscall_io = recibir_syscall_IO(cpu->fd_dispatch);
                actualizar_pc_de_proceso(cpu->proceso_actual,syscall_io->pc); 
                syscall_IO(cpu->proceso_actual,syscall_io->nombre_io,syscall_io->tiempo);
                liberar_cpu(cpu,false);
                liberar_syscall_IO(syscall_io);
                break;

            case SYSCALL_DUMP_MEMORY:
                log_debug(kernel_log, "SYSCALL DUMP MEMORY de CPU[%s] - Proceso<%d>",cpu->id,cpu->proceso_actual->pid);
                log_info(kernel_log, "## (%d) - Solicitó syscall: DUMP_MEMORY", cpu->proceso_actual->pid);
                actualizar_pc_de_proceso(cpu->proceso_actual,recibir_PC(cpu->fd_dispatch));  
                syscall_DUMP_MEMORY(cpu->proceso_actual);  
                liberar_cpu(cpu,false);
                break;

            case DESALOJO_INTERRUPCION:
                proceso_kernel_cpu* proceso_desalojado = recibir_desalojo_interrupcion(cpu->fd_dispatch);
                t_pcb* proceso = cpu->proceso_actual;
                liberar_cpu(cpu,true);
                log_info(kernel_log, "## (%d) - Desalojado por algoritmo SJF/SRT", cpu->proceso_actual->pid);
                
                log_debug(kernel_log, "Desalojo por Interrupcion de CPU[%s] - Proceso<%d>",cpu->id,proceso_desalojado->pid);
                actualizar_pc_de_proceso(cpu->proceso_actual,proceso_desalojado->pc);
                agregar_proceso_a_ready(proceso); 
                free(proceso_desalojado);

            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_DISPATCH [%s]", cpu->id);
                return; 
            default:
                log_warning(kernel_log, "Código desconocido por dispatch [%s]: %d",cpu->id, cop_op);
                break;
        }
    }
}

void* manejar_cliente_cpu_interrupt(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    log_debug(kernel_log, "Atendiendo cliente CPU_INTERRUPT fd[%d]", fd);
    char* id = recibir_handshake_id(fd, HANDSHAKE_CPU_KERNEL_INTERRUPT, kernel_log,"CPU-INTERRUPT");
    if (id!= NULL) {
        t_cpu* cpu = registar_cpu(id, fd, false);
        atender_cpu_interrupt(cpu);
    }
    else{
        free(id);
    }
    return NULL;
}

void atender_cpu_interrupt(t_cpu* cpu) {
    while (1) {
        int cop_op = recibir_operacion(cpu->fd_interrupt);
        switch (cop_op) {
            case ERROR:
                log_error(kernel_log, "Desconexión de CPU_INTERRUPT [%s]", cpu->id);
                return;
            default:
                log_warning(kernel_log, "Código desconocido por interrupt [%s]: %d",cpu->id, cop_op);
                break;
        }
    }
}