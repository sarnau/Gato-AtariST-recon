// Cancels analysis queued only by synthetic A5/data-model changes.
//@category Gato

import ghidra.app.plugin.core.analysis.AutoAnalysisManager;
import ghidra.app.script.GhidraScript;
import ghidra.framework.model.TransactionInfo;

public class CancelPendingSyntheticAnalysis extends GhidraScript {
    @Override
    public AnalysisMode getScriptAnalysisMode() {
        return AnalysisMode.DISABLED;
    }

    @Override
    public void run() throws Exception {
        AutoAnalysisManager manager =
            AutoAnalysisManager.getAnalysisManager(currentProgram);
        manager.cancelQueuedTasks();
        println("Cancelled pending synthetic-model analysis for " +
            currentProgram.getName() + "; analyzing=" + manager.isAnalyzing());
        TransactionInfo transaction = currentProgram.getCurrentTransactionInfo();
        if (transaction == null) {
            println("No active program transaction.");
        }
        else {
            println("Active transaction: id=" + transaction.getID() +
                ", description=" + transaction.getDescription() +
                ", status=" + transaction.getStatus() +
                ", subtransactions=" + transaction.getOpenSubTransactions());
        }
    }
}
