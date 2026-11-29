#pragma once

class RuleSet {
public:
	virtual ~RuleSet();

	virtual int attackResult(int attackFingers, int targetFingers) const = 0;

};

class EliminationRules : public RuleSet {
public:
	int attackResult(int attackerFingers, int targetFingers) const override;
};

class ModuloRules : public RuleSet {
public:
	int attackResult(int attackerFingers, int targetFingers) const override;
};